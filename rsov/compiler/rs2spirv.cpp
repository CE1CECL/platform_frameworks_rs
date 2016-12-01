/*
 * Copyright 2016, The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "RSSPIRVWriter.h"
#include "spirv-tools/libspirv.h"
#include "spirv_target_env.h"
#include "unit_tests/TestRunner.h"
#include "llvm/Bitcode/ReaderWriter.h"
#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Module.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/DataStream.h"
#include "llvm/Support/Debug.h"
#include "llvm/Support/FileSystem.h"
#include "llvm/Support/PrettyStackTrace.h"
#include "llvm/Support/SPIRV.h"
#include "llvm/Support/Signals.h"
#include "llvm/Support/ToolOutputFile.h"
#include "llvm/Support/raw_ostream.h"

#include <fstream>
#include <iterator>

#define DEBUG_TYPE "rs2spirv"

namespace kExt {
const char SPIRVBinary[] = ".spv";
const char SPIRVText[] = ".spt";
}

using namespace llvm;

static cl::opt<std::string> InputFile(cl::Positional, cl::desc("<input file>"),
                                      cl::init("-"));

static cl::opt<std::string> OutputFile("o",
                                       cl::desc("Override output filename"),
                                       cl::value_desc("filename"));

static cl::opt<std::string>
    KernelFile("lk", cl::desc("File with a compute shader kernel"),
               cl::value_desc("kernel.spt"));

static cl::opt<std::string> WrapperFile(
    "lw",
    cl::desc("Generated wrapper file"
             "(with entrypoint function and input/output images or buffers)"),
    cl::value_desc("wrapper.spt"));

static cl::opt<bool> IsPrintAsWords(
    "print-as-words",
    cl::desc("Print an input .spv file as a brace-init-list of words"),
    cl::init(false));

static cl::opt<bool>
    IsRegularization("s",
                     cl::desc("Regularize LLVM to be representable by SPIR-V"));

static cl::opt<bool> RunAssembler(
    "as", cl::desc("Create a SPIR-V binary module from SPIR-V assembly text"),
    cl::init(false));

static cl::opt<bool>
    RunDisassembler("dis", cl::desc("Disassemble a SPIR-V binary module"),
                    cl::init(false));

static cl::opt<bool> RunValidator("val",
                                  cl::desc("Validate a SPIR-V binary module"),
                                  cl::init(false));

#ifdef RS2SPIRV_DEBUG
static cl::opt<bool> RunTests("run-tests", cl::desc("Run unit tests"),
                              cl::init(false));
#endif

namespace SPIRV {
extern bool SPIRVUseTextFormat;
}

static std::string removeExt(const std::string &FileName) {
  size_t Pos = FileName.find_last_of(".");
  if (Pos != std::string::npos)
    return FileName.substr(0, Pos);
  return FileName;
}

template <typename T>
static std::vector<T> readFile(const char *filename, int *err) {
  std::filebuf fb;
  if (!fb.open(filename, std::ios::in | std::ios::binary)) {
    errs() << "fail to open " << filename << "\n";
    *err = -1000;
    return std::vector<T>();
  }

  std::istream ifs(&fb);

  ifs.seekg(0, ifs.end);
  int length = ifs.tellg();
  ifs.seekg(0, ifs.beg);

  if ((length % sizeof(T)) != 0) {
    errs() << "file size is not multiples of " << sizeof(T) << "\n";
    *err = -1001;
    return std::vector<T>();
  }

  std::vector<T> contents(length / sizeof(T));

  if (!ifs.read((char *)(contents.data()), length)) {
    errs() << "fail to read " << filename << "\n";
    *err = -1002;
    return std::vector<T>();
  }

  fb.close();

  *err = 0;
  return contents;
}

template <typename T>
static int writeFile(const char *filename, const T *contents, size_t count) {
  std::filebuf fb;
  if (!fb.open(filename, std::ios::out | std::ios::binary)) {
    errs() << "fail to open " << filename << "\n";
    return -2000;
  }

  std::ostream ofs(&fb);
  if (!ofs.write((char *)(contents), sizeof(T) * count)) {
    errs() << "fail to write " << filename << "\n";
    return -2001;
  }

  fb.close();
  return 0;
}

static int convertLLVMToSPIRV() {
  if (!KernelFile.empty() && !WrapperFile.empty()) {
    DEBUG(dbgs() << "Link " << KernelFile << " into " << WrapperFile << "\n");
    if (!rs2spirv::Link(KernelFile, WrapperFile, OutputFile)) {
      errs() << "Linking failed!\n\n";
      return -1;
    }
    return 0;
  }

  LLVMContext Context;

  std::string Err;
  auto DS = getDataFileStreamer(InputFile, &Err);
  if (!DS) {
    errs() << "Fails to open input file: " << Err;
    return -1;
  }

  ErrorOr<std::unique_ptr<Module>> MOrErr =
      getStreamedBitcodeModule(InputFile, std::move(DS), Context);

  if (std::error_code EC = MOrErr.getError()) {
    errs() << "Fails to load bitcode: " << EC.message();
    return -1;
  }

  std::unique_ptr<Module> M = std::move(*MOrErr);

  if (std::error_code EC = M->materializeAll()) {
    errs() << "Fails to materialize: " << EC.message();
    return -1;
  }

  if (OutputFile.empty()) {
    if (InputFile == "-")
      OutputFile = "-";
    else
      OutputFile = removeExt(InputFile) + kExt::SPIRVBinary;
  }

  llvm::StringRef outFile(OutputFile);
  std::error_code EC;
  llvm::raw_fd_ostream OFS(outFile, EC, llvm::sys::fs::F_None);
  if (!rs2spirv::WriteSPIRV(M.get(), OFS, Err)) {
    errs() << "Fails to save LLVM as SPIRV: " << Err << '\n';
    return -1;
  }

  return 0;
}

static int printAsWords() {
  int err;
  auto contents = readFile<uint32_t>(InputFile.c_str(), &err);
  if (err) {
    return err;
  }

  outs() << "{";

  for (uint32_t val : contents) {
    outs() << val << ",";
  }

  outs() << "}\n";

  return 0;
}

static int assemble() {
  if (OutputFile.empty()) {
    if (InputFile == "-")
      OutputFile = "-";
    else
      OutputFile = removeExt(InputFile) + kExt::SPIRVBinary;
  }

  spv_target_env target_env = SPV_ENV_UNIVERSAL_1_1;

  int err;
  std::vector<char> contents = readFile<char>(InputFile.c_str(), &err);
  if (err) {
    return err;
  }

  spv_binary binary;
  spv_diagnostic diagnostic = nullptr;
  spv_context context = spvContextCreate(target_env);
  spv_result_t res = spvTextToBinary(context, contents.data(), contents.size(),
                                     &binary, &diagnostic);
  spvContextDestroy(context);
  if (res) {
    spvDiagnosticPrint(diagnostic);
    spvDiagnosticDestroy(diagnostic);
    return res;
  }

  err =
      writeFile<uint32_t>(OutputFile.c_str(), binary->code, binary->wordCount);

  spvBinaryDestroy(binary);

  return err;
}

static int disassemble() {
  if (OutputFile.empty()) {
    if (InputFile == "-")
      OutputFile = "-";
    else
      OutputFile = removeExt(InputFile) + kExt::SPIRVText;
  }

  spv_target_env target_env = SPV_ENV_UNIVERSAL_1_1;

  int err;
  auto contents = readFile<uint32_t>(InputFile.c_str(), &err);
  if (err) {
    return err;
  }

  spv_text text = nullptr;
  spv_diagnostic diagnostic = nullptr;
  spv_context context = spvContextCreate(target_env);
  uint32_t options = SPV_BINARY_TO_TEXT_OPTION_NONE |
                     SPV_BINARY_TO_TEXT_OPTION_INDENT |
                     SPV_BINARY_TO_TEXT_OPTION_FRIENDLY_NAMES;
  spv_result_t res = spvBinaryToText(context, contents.data(), contents.size(),
                                     options, &text, &diagnostic);
  spvContextDestroy(context);
  if (res) {
    spvDiagnosticPrint(diagnostic);
    spvDiagnosticDestroy(diagnostic);
    return res;
  }

  err = writeFile<char>(OutputFile.c_str(), text->str, text->length);

  spvTextDestroy(text);

  return err;
}

static int validate() {
  spv_target_env target_env = SPV_ENV_UNIVERSAL_1_1;

  int err;
  auto contents = readFile<uint32_t>(InputFile.c_str(), &err);
  if (err) {
    return err;
  }

  spv_const_binary_t binary = {contents.data(), contents.size()};

  spv_diagnostic diagnostic = nullptr;
  spv_context context = spvContextCreate(target_env);
  spv_result_t res = spvValidate(context, &binary, &diagnostic);
  spvContextDestroy(context);
  if (res) {
    spvDiagnosticPrint(diagnostic);
    spvDiagnosticDestroy(diagnostic);
    return res;
  }

  return 0;
}

int main(int ac, char **av) {
  EnablePrettyStackTrace();
  sys::PrintStackTraceOnErrorSignal(av[0]);
  PrettyStackTraceProgram X(ac, av);

  cl::ParseCommandLineOptions(ac, av, "RenderScript to SPIRV translator");

#ifdef RS2SPIRV_DEBUG
  if (RunTests) {
    return rs2spirv::TestRunnerContext::runTests();
  }
#endif

  if (IsPrintAsWords) {
    return printAsWords();
  }

  if (RunAssembler) {
    return assemble();
  }

  if (RunDisassembler) {
    return disassemble();
  }

  if (RunValidator) {
    return validate();
  }

  return convertLLVMToSPIRV();
}
