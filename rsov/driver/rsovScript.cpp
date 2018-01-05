/*
 * Copyright (C) 2016 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "rsovScript.h"

#include "bcinfo/MetadataExtractor.h"
#include "module.h"
#include "rsContext.h"
#include "rsDefines.h"
#include "rsType.h"
#include "rsUtils.h"
#include "rsovAllocation.h"
#include "rsovContext.h"
#include "rsovCore.h"
#include "spirit/file_utils.h"
#include "spirit/instructions.h"
#include "spirit/module.h"

#include <time.h>

#include <fstream>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>

extern "C" {
char *__GPUBlock = nullptr;
}

namespace android {
namespace renderscript {
namespace rsov {

namespace {

static const char COMPILER_EXE_PATH[] = "/system/bin/rs2spirv";
// TODO: Runtime lib path will be different for arm and aarch64.
static const char DEFAULT_LIB_PATH[] = "/system/lib64/libclcore_rsov.bc";

std::vector<const char *> setCompilerArgs(const char *bcFileName,
                                          const char *cacheDir) {
  rsAssert(bcFileName && cacheDir);

  std::vector<const char *> args;

  args.push_back(COMPILER_EXE_PATH);
  args.push_back("-l");
  args.push_back(DEFAULT_LIB_PATH);
  args.push_back(bcFileName);

#ifdef USE_IMAGE
  args.push_back("-i");
#endif

#ifdef USE_PUSH_CONSTANTS_FOR_GLOBALS
  args.push_back("-p");
#endif

  args.push_back(nullptr);
  return args;
}

void writeBytes(const char *filename, const char *bytes, size_t size) {
  std::ofstream ofs(filename, std::ios::binary);
  ofs.write(bytes, size);
  ofs.close();
}

std::vector<uint32_t> readWords(const char *filename) {
  std::ifstream ifs(filename, std::ios::binary);

  ifs.seekg(0, ifs.end);
  int length = ifs.tellg();
  ifs.seekg(0, ifs.beg);

  rsAssert(((length & 3) == 0) && "File size expected to be multiples of 4");

  std::vector<uint32_t> spvWords(length / sizeof(uint32_t));

  ifs.read((char *)(spvWords.data()), length);

  ifs.close();

  return spvWords;
}

std::vector<uint32_t> compileBitcode(const char *resName, const char *cacheDir,
                                     const char *bitcode, size_t bitcodeSize,
                                     std::vector<uint8_t> &modifiedBitcode) {
  rsAssert(bitcode && bitcodeSize);

  // TODO: Cache the generated code

  std::string bcFileName(cacheDir);
  bcFileName.append("/");
  bcFileName.append(resName);
  bcFileName.append(".bc");

  writeBytes(bcFileName.c_str(), bitcode, bitcodeSize);

  auto args = setCompilerArgs(bcFileName.c_str(), cacheDir);

  char buf[PROP_VALUE_MAX];
  property_get("debug.rs.rsov.compile", buf, "");

  if (!buf[0] || (buf[0] != '0' || buf[1])) {
    if (!rsuExecuteCommand(COMPILER_EXE_PATH, args.size() - 1, args.data())) {
      ALOGE("compiler command line failed");
      return std::vector<uint32_t>();
    }

    ALOGV("compiler command line succeeded");
  }

  std::string spvFileName(cacheDir);
  spvFileName.append("/");
  spvFileName.append(resName);
  spvFileName.append(".spv");

  std::string modifiedBCFileName(cacheDir);
  modifiedBCFileName.append("/").append(resName).append("_modified.bc");

  args.pop_back();
  args.push_back("-bc");
  args.push_back(modifiedBCFileName.c_str());
  args.push_back(nullptr);

  if (!rsuExecuteCommand(COMPILER_EXE_PATH, args.size() - 1, args.data())) {
    ALOGE("compiler command line to create modified bitcode failed");
    return std::vector<uint32_t>();
  }

  modifiedBitcode = android::spirit::readFile<uint8_t>(modifiedBCFileName);

  return readWords(spvFileName.c_str());
}

void splitIntegers(const std::string &str, char delimiter,
                   std::vector<uint32_t> *integers) {
  std::stringstream ss(str);
  std::string tok;

  while (std::getline(ss, tok, delimiter)) {
    const uint32_t value = static_cast<uint32_t>(std::stoi(tok));
    integers->push_back(value);
  }
}

// Assuming all input Allocations and the output Allocation are of the same
// dimensions
bool getWorkSize(const std::vector<const RSoVAllocation *> &inputs,
                 const RSoVAllocation *output, uint32_t work_size[]) {
  if (output) {
    work_size[0] = output->getWidth();
    work_size[1] = rsMax(output->getHeight(), 1U);
    work_size[2] = rsMax(output->getDepth(), 1U);
    return true;
  }

  if (!inputs.empty()) {
    work_size[0] = inputs[0]->getWidth();
    work_size[1] = rsMax(inputs[0]->getHeight(), 1U);
    work_size[2] = rsMax(inputs[0]->getDepth(), 1U);
    return true;
  }

  work_size[0] = work_size[1] = work_size[2] = 0;

  return false;
}

void getWorkgroupSize(VkPhysicalDevice gpu, const uint32_t work_size[3],
                      uint32_t workgroup_size[3], uint32_t workgroup_count[3]) {
  VkPhysicalDeviceProperties props;
  vkGetPhysicalDeviceProperties(gpu, &props);

  for (int i = 0; i < 3; i++) {
    const uint32_t size = work_size[i];
    const uint32_t max_group_size = props.limits.maxComputeWorkGroupSize[i];
    // TODO: skip c's that contains a factor that is known not to divide size
    for (uint32_t c = 1; c <= size; c++) {
      const uint32_t group_size = size / c;
      if (group_size * c == size && group_size < max_group_size) {
        workgroup_size[i] = group_size;
        workgroup_count[i] = c;
        break;
      }
    }
  }
}

}  // anonymous namespace

bool RSoVScript::isScriptCpuBacked(const Script *s) {
  return s->mHal.info.mVersionMinor == CPU_SCRIPT_MAGIC_NUMBER;
}

void RSoVScript::initScriptOnCpu(Script *s, RsdCpuReference::CpuScript *cs) {
  s->mHal.drv = cs;
  s->mHal.info.mVersionMajor = 0;  // Unused. Don't care.
  s->mHal.info.mVersionMinor = CPU_SCRIPT_MAGIC_NUMBER;
}

void RSoVScript::initScriptOnRSoV(Script *s, RSoVScript *rsovScript) {
  s->mHal.drv = rsovScript;
  s->mHal.info.mVersionMajor = 0;  // Unused. Don't care.
  s->mHal.info.mVersionMinor = 0;
}

using android::spirit::Module;
using android::spirit::Deserialize;

RSoVScript::RSoVScript(RSoVContext *context, std::vector<uint32_t> &&spvWords,
                       bcinfo::MetadataExtractor *ME)
  : //mRSoV(context),
  //mPhysicalDevice(context->getPhysicalDevice()),
      mDevice(context->getDevice()),
      mSPIRVWords(std::move(spvWords)),
      mME(ME),
      // TODO: Avoid fixed size 20
      mGlobalAllocations(20, nullptr),
      mReadOnlyGlobalAllocations(20, 0) {
  std::unique_ptr<Module> module(Deserialize<Module>(mSPIRVWords));

  const std::string &strGlobalSize =
      module->findStringOfPrefix(".rsov.GlobalSize:");
  if (strGlobalSize.empty()) {
    mGlobals.reset(new RSoVBuffer(context, 4));
#ifdef USE_PUSH_CONSTANTS_FOR_GLOBALS
    mGlobalSize = 0;
    __GPUBlock = nullptr;
#endif
  } else {
    const size_t colonPosSize = strGlobalSize.find(':');
    const std::string &strVal = strGlobalSize.substr(colonPosSize + 1);
    const uint64_t globalSize = static_cast<uint64_t>(std::stol(strVal));
    if (globalSize > 0) {
      mGlobals.reset(new RSoVBuffer(context, globalSize));
      __GPUBlock = mGlobals->getHostPtr();
      mGlobalSize = globalSize;
      const std::string &offsetStr =
        module->findStringOfPrefix(".rsov.ExportedVars:");
      const size_t colonPos = offsetStr.find(':');
      splitIntegers(offsetStr.substr(colonPos + 1), ';', &mExportedVarOffsets);
    }
  }

  const std::string &readOnlyFlagStr =
        module->findStringOfPrefix(".rsov.ReadOnlyGlobalAllocations:");
  ALOGV("read only allocation flag string: %s", readOnlyFlagStr.c_str());
  if (!readOnlyFlagStr.empty()) {
    const size_t colonPos = readOnlyFlagStr.find(':');
    splitIntegers(readOnlyFlagStr.substr(colonPos + 1), ';',
                  &mReadOnlyGlobalAllocations);
    for (size_t i = 0; i < mReadOnlyGlobalAllocations.size(); i++) {
      ALOGV("flag %u: %d", (uint32_t)i, mReadOnlyGlobalAllocations[i]);
    }
  }

  InitShaderModule(mSPIRVWords);
  // InitPipelineCache();
  // InitDescriptorAndPipelineLayouts(10, 1);
  // InitDescriptorPool(10, 1);

  const char **RSKernelNames = mME->getExportForEachNameList();
  size_t RSKernelCount = mME->getExportForEachSignatureCount();

  rsAssert(RSKernelNames);

  for (uint32_t i = 0; i < RSKernelCount; i++) {
    std::string entryName("entry_");
    entryName.append(RSKernelNames[i]);
    mKernels.push_back(new RSoVKernel(context, this, entryName));
  }
}

RSoVScript::~RSoVScript() {
  delete mCpuScript;
  delete mME;
  vkDestroyShaderModule(mDevice, mShaderModule, nullptr);
}

void RSoVScript::populateScript(Script *) {}

void RSoVScript::invokeFunction(uint32_t slot, const void *params,
                                size_t paramLength) {
  getCpuScript()->invokeFunction(slot, params, paramLength);
}

int RSoVScript::invokeRoot() { return getCpuScript()->invokeRoot(); }

void RSoVScript::invokeForEach(uint32_t slot, const Allocation **ains,
                               uint32_t inLen, Allocation *aout,
                               const void *usr, uint32_t usrLen,
                               const RsScriptCall *sc) {
  rsAssert(ains || inLen == 0 || aout);
  std::vector<const RSoVAllocation *> inputAllocations(inLen);
  for (uint32_t i = 0; i < inLen; ++i) {
    inputAllocations[i] = static_cast<RSoVAllocation *>(ains[i]->mHal.drv);
  }
  RSoVAllocation *outputAllocation = aout ?
      static_cast<RSoVAllocation *>(aout->mHal.drv) : nullptr;
  mKernels[slot]->run(inputAllocations, outputAllocation);
}

void RSoVScript::invokeReduce(uint32_t slot, const Allocation **ains,
                              uint32_t inLen, Allocation *aout,
                              const RsScriptCall *sc) {
  getCpuScript()->invokeReduce(slot, ains, inLen, aout, sc);
}

void RSoVScript::invokeInit() { getCpuScript()->invokeInit(); }

void RSoVScript::invokeFreeChildren() {
  // TODO: implement this
}

void RSoVScript::setGlobalVar(uint32_t slot, const void *data,
                              size_t dataLength) {
  rsAssert(__GPUBlock != nullptr);
  const uint32_t offset = GetExportedVarOffset(slot);
  memcpy(__GPUBlock + offset, data, dataLength);
}

void RSoVScript::getGlobalVar(uint32_t slot, void *data, size_t dataLength) {
  rsAssert(__GPUBlock != nullptr);
  const uint32_t offset = GetExportedVarOffset(slot);
  memcpy(data, __GPUBlock + offset, dataLength);
}

void RSoVScript::setGlobalVarWithElemDims(uint32_t slot, const void *data,
                                          size_t dataLength,
                                          const Element *elem,
                                          const uint32_t *dims,
                                          size_t dimLength) {
  rsAssert(__GPUBlock != nullptr);
  const uint32_t offset = GetExportedVarOffset(slot);
  char *destPtr = __GPUBlock + offset;

  // We want to look at dimension in terms of integer components,
  // but dimLength is given in terms of bytes.
  dimLength /= sizeof(int);

  // Only a single dimension is currently supported.
  rsAssert(dimLength == 1);
  if (dimLength != 1) {
    return;
  }

  // First do the increment loop.
  size_t stride = elem->getSizeBytes();
  const char *cVal = reinterpret_cast<const char *>(data);
  for (uint32_t i = 0; i < dims[0]; i++) {
    elem->incRefs(cVal);
    cVal += stride;
  }

  // Decrement loop comes after (to prevent race conditions).
  char *oldVal = destPtr;
  for (uint32_t i = 0; i < dims[0]; i++) {
    elem->decRefs(oldVal);
    oldVal += stride;
  }

  memcpy(destPtr, data, dataLength);
}

void RSoVScript::setGlobalBind(uint32_t slot, Allocation *data) {
  ALOGV("%s succeeded.", __FUNCTION__);
  // TODO: implement this
}

void RSoVScript::setGlobalObj(uint32_t slot, ObjectBase *obj) {
  const android::renderscript::Allocation *GA =
      static_cast<const android::renderscript::Allocation *>(obj);
  mGlobalAllocations[slot] = static_cast<RSoVAllocation *>(GA->mHal.drv);
  if (mReadOnlyGlobalAllocations[slot]) {
    mGlobalAllocations[slot]->setBackedByImage();
  }
}

Allocation *RSoVScript::getAllocationForPointer(const void *ptr) const {
  // TODO: implement this
  return nullptr;
}

int RSoVScript::getGlobalEntries() const {
  // TODO: implement this
  return 0;
}

const char *RSoVScript::getGlobalName(int i) const {
  // TODO: implement this
  return nullptr;
}

const void *RSoVScript::getGlobalAddress(int i) const {
  // TODO: implement this
  return nullptr;
}

size_t RSoVScript::getGlobalSize(int i) const {
  // TODO: implement this
  return 0;
}

uint32_t RSoVScript::getGlobalProperties(int i) const {
  // TODO: implement this
  return 0;
}

void RSoVKernel::InitDescriptorAndPipelineLayouts() {
  uint32_t inLen, outLen;
  // Binding 0: The single buffer for all non-allocation global variables
  // Binding 1: Not used
  // Binding 2: The first global allocation
  // ...
  // Binding n+1 : The nth global allocation
  // 
  // Binding 1000: output allocation, if exists
  // Binding 1001: The first input
  // Binding 1002: The second input
  // ...

  // TODO: should be 1 + outLen + inLen + num_global_allocs

  // uint32_t total_bindings = 2 + outLen + inLen + mGlobalAllocations.size();

  // EXPERIMENTAL!!!!
  outLen = 1;
  inLen = 10;

  std::vector<VkDescriptorSetLayoutBinding> bindings;

    bindings.push_back({
        .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
          .descriptorCount = 1,
          .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT,
          .binding = 0,
    });

#ifdef USE_IMAGE
  //for (uint32_t i = 0; i < mReadOnlyGlobalAllocations.size(); i++) {
  for (uint32_t i = 0; i < 20; i++) {
#else
  //for (uint32_t i = 0; i < mGlobalAllocations.size(); i++) {
  for (uint32_t i = 0; i < 20; i++) {
#endif
    // TODO: There may not be 20 global allocations, in which case
    // mReadOnlyGlobalAllocations[i] would be an invalid reference.
    const VkDescriptorType descType =
#ifdef USE_IMAGE
      mScript->isReadOnlyGlobalAllocation(i) ?
      VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE :
      VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
#elif defined(USE_STORAGE_IMAGE)
    VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
#else
    VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
#endif
    bindings.push_back({
        .descriptorType = descType,
        .descriptorCount = 1,
        .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT,
        .binding = i + 2,
    });
  }

  if (outLen == 1) {
    bindings.push_back({
        .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
        .descriptorCount = 1,
        .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT,
        .binding = 1000,
    });
  }

  for (uint32_t i = 0; i < inLen; i++) {
    bindings.push_back({
        .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
        .descriptorCount = 1,
        .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT,
        .binding = i + 1001,
    });
  }

  VkDescriptorSetLayoutCreateInfo descriptor_layout = {
      .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
      .pNext = nullptr,
      .flags = 0,
      .bindingCount = static_cast<uint32_t>(bindings.size()),
      .pBindings = bindings.data(),
  };

  VkResult res;

  mDescLayout.resize(NUM_DESCRIPTOR_SETS);
  res = vkCreateDescriptorSetLayout(mDevice, &descriptor_layout, NULL,
                                    mDescLayout.data());
  rsAssert(res == VK_SUCCESS);

#ifdef USE_PUSH_CONSTANTS_FOR_GLOBALS
  VkPushConstantRange push_constant_range = {
      .stageFlags = VK_SHADER_STAGE_COMPUTE_BIT,
      .offset = 0,
      .size = mScript->getGlobalSize(),
  };
#endif

  /* Now use the descriptor layout to create a pipeline layout */
  VkPipelineLayoutCreateInfo pPipelineLayoutCreateInfo = {
      .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
      .pNext = nullptr,
#ifdef USE_PUSH_CONSTANTS_FOR_GLOBALS
      .pushConstantRangeCount = 1,
      .pPushConstantRanges = &push_constant_range,
#else
      .pushConstantRangeCount = 0,
      .pPushConstantRanges = nullptr,
#endif
      .setLayoutCount = NUM_DESCRIPTOR_SETS,
      .pSetLayouts = mDescLayout.data(),
  };

  res = vkCreatePipelineLayout(mDevice, &pPipelineLayoutCreateInfo, NULL,
                               &mPipelineLayout);
  rsAssert(res == VK_SUCCESS);
}

void RSoVKernel::InitDescriptorPool() {
  uint32_t inLen, outLen;
  // EXPERIMENTAL!!!!
  inLen = 10;
  outLen = 1;

  VkResult res;
  // 1 global buffer, 1 global allocation metadata buffer, 1 output allocation,
  // and inLen input allocations
  VkDescriptorPoolSize type_count[] = {{
      .type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
      .descriptorCount = 2 + outLen + inLen +
#ifdef USE_IMAGE
      //(uint32_t)mReadOnlyGlobalAllocations.size(),
      20,
#else
      //(uint32_t)mGlobalAllocations.size(),
      20,
#endif
    },
#ifdef USE_IMAGE
    {
#ifndef USE_STORAGE_IMAGE
      .type = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE,
#else
      .type = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE,
#endif
      //.descriptorCount = (uint32_t)mReadOnlyGlobalAllocations.size(),
      .descriptorCount = 20,
    },
#endif
  };

  VkDescriptorPoolCreateInfo descriptor_pool = {
      .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
      .pNext = nullptr,
      .maxSets = 1,
      .poolSizeCount = sizeof(type_count) / sizeof(type_count[0]),// NELEM(type_count),
      .pPoolSizes = type_count,
  };

  res = vkCreateDescriptorPool(mDevice, &descriptor_pool, NULL, &mDescPool);
  rsAssert(res == VK_SUCCESS);
}

void RSoVKernel::InitDescriptorSet(
    const std::vector<const RSoVAllocation *> &inputAllocations,
    RSoVAllocation *outputAllocation) {
  VkResult res;

  VkDescriptorSetAllocateInfo alloc_info = {
      .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
      .pNext = NULL,
      .descriptorPool = mDescPool,
      .descriptorSetCount = NUM_DESCRIPTOR_SETS,
      .pSetLayouts = mDescLayout.data(),
  };

  mDescSet.resize(NUM_DESCRIPTOR_SETS);
  res = vkAllocateDescriptorSets(mDevice, &alloc_info, mDescSet.data());
  rsAssert(res == VK_SUCCESS);

  std::vector<VkWriteDescriptorSet> writes;

  // Global variables
    writes.push_back({
          .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
          .dstSet = mDescSet[0],
          .dstBinding = 0,
          .dstArrayElement = 0,
          .descriptorCount = 1,
          .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
          .pBufferInfo = mScript->getGlobals()->getBufferInfo(),
    });

  // Global Allocations
#ifdef USE_IMAGE
  //for (uint32_t i = 0; i < mReadOnlyGlobalAllocations.size(); i++) {
  for (uint32_t i = 0; i < 20; i++) {
    ALOGV("flag %u: %d", (uint32_t)i, mScript->isReadOnlyGlobalAllocation(i));
#else
  //for (uint32_t i = 0; i < mGlobalAllocations.size(); i++) {
  for (uint32_t i = 0; i < 20; i++) {
#endif
    RSoVAllocation *a = mScript->getGlobalAllocation(i);
    if (!a) {
      continue;
    }
#if 1  // DEBUGGING!!!
    writes.push_back({
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = mDescSet[0],
        .dstBinding = i + 2,
        .dstArrayElement = 0,
        .descriptorCount = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
#ifndef USE_DEVICE_LOCAL_MEMORY
        .pBufferInfo = a->getBuffer()->getBufferInfo(),
#else
        .pBufferInfo = a->getDeviceLocalBuffer()->getBufferInfo(),
#endif
    });

#ifdef USE_IMAGE
    if (mScript->isReadOnlyGlobalAllocation(i)) {
      ALOGV("Binding slot %d to an image", i);
      auto &latest = writes.back();
#ifndef USE_STORAGE_IMAGE
      latest.descriptorType = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
#else
      latest.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
#endif
      latest.pBufferInfo = nullptr;
      latest.pImageInfo = &a->getImage()->getImageInfo();
    } else {
      ALOGV("Binding slot %d to a buffer", i);
    }
#endif  // USE_IMAGE
#else  // DEBUGGING!!!
    ALOGV("Binding slot %d to an image: %p", i, a->getImage());
    ALOGV("image info: %p", &a->getImage()->getImageInfo());
    writes.push_back({
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = mDescSet[0],
        .dstBinding = i + 2,
        .dstArrayElement = 0,
        .descriptorCount = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE,
        .pImageInfo = &a->getImage()->getImageInfo()
    });
#endif  // DEBUGGING!!!
  }

  // Output Allocation, if applicable.
  if (outputAllocation) {
    writes.push_back({
          .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
          .dstSet = mDescSet[0],
          .dstBinding = 1000,
          .dstArrayElement = 0,
          .descriptorCount = 1,
          .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
          .pBufferInfo = outputAllocation->getBuffer()->getBufferInfo(),
    });
  }

  // Input Allocations
  for (uint32_t i = 0; i < inputAllocations.size(); ++i) {
    writes.push_back({
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = mDescSet[0],
        .dstBinding = i + 1001,  // input allocations start from binding 1001
        .dstArrayElement = 0,
        .descriptorCount = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
        .pBufferInfo = inputAllocations[i]->getBuffer()->getBufferInfo(),
    });
  }

  vkUpdateDescriptorSets(mDevice, writes.size(), writes.data(), 0, NULL);
}

void RSoVScript::InitShaderModule(const std::vector<uint32_t> &words) {
  VkShaderModuleCreateInfo moduleCreateInfo = {
      .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
      .pNext = nullptr,
      .flags = 0,
      .codeSize = words.size() * sizeof(unsigned int),
      .pCode = words.data(),
  };
  VkResult res = vkCreateShaderModule(mDevice, &moduleCreateInfo, NULL,
                                      &mShaderModule);
  rsAssert(res == VK_SUCCESS);
}

void RSoVKernel::InitPipelineCache() {
  VkResult res;
  VkPipelineCacheCreateInfo pipelineCacheCreateInfo = {
      .sType = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO,
      .pNext = nullptr,
      .flags = 0,
      .initialDataSize = 0,
      .pInitialData = nullptr,
  };

  res = vkCreatePipelineCache(
    mDevice,
    &pipelineCacheCreateInfo,
    nullptr,
    &mPipelineCache);
  rsAssert(res == VK_SUCCESS);
}

void RSoVKernel::InitPipeline(const uint32_t workgroup_size[]) {
  VkResult res;

  VkComputePipelineCreateInfo pipeline_info = {
      .sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO,
      .pNext = nullptr,
      .layout = mPipelineLayout,
      .basePipelineHandle = VK_NULL_HANDLE,
      .basePipelineIndex = 0,
      .flags = 0,
  };

  static const VkSpecializationMapEntry entries[] = {
      {.constantID = 101,
       .offset = 0 * sizeof(uint32_t),
       .size = sizeof(uint32_t)},
      {.constantID = 102,
       .offset = 1 * sizeof(uint32_t),
       .size = sizeof(uint32_t)},
      {.constantID = 103,
       .offset = 2 * sizeof(uint32_t),
       .size = sizeof(uint32_t)}};

  static VkSpecializationInfo spec_info = {
      .mapEntryCount = 3,
      .pMapEntries = entries,
      .dataSize = 3 * sizeof(uint32_t),
  };

  spec_info.pData = workgroup_size;

  pipeline_info.stage.sType =
      VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
  pipeline_info.stage.pNext = nullptr;
  pipeline_info.stage.pSpecializationInfo = &spec_info;
  pipeline_info.stage.flags = 0;
  pipeline_info.stage.stage = VK_SHADER_STAGE_COMPUTE_BIT;
  pipeline_info.stage.pName = mName.c_str();
  pipeline_info.stage.module = mScript->getShaderModule();

  clock_t t0 = clock();
  res = vkCreateComputePipelines(mDevice, mPipelineCache, 1, &pipeline_info,
                                 NULL, &mComputePipeline);
  rsAssert(res == VK_SUCCESS);
  clock_t t1 = clock();
  float elapsed = ((float)t1 - t0) / CLOCKS_PER_SEC;
  ALOGI("time to create pipeline: %.2g ms", elapsed * 1000);
}

RSoVKernel::RSoVKernel(RSoVContext *context,
                       RSoVScript *script, const std::string &name) :
  mScript(script), mRSoV(context),       mPhysicalDevice(context->getPhysicalDevice()),
mDevice(context->getDevice()), mName(name) {
  InitDescriptorAndPipelineLayouts();
}

RSoVKernel::~RSoVKernel() {
  for (auto &p : mPipelines) {
    vkDestroyPipeline(mDevice, p.second, nullptr);
  }
}

VkPipeline RSoVKernel::getPipeline(uint32_t workgroup_size[3]) {
  std::array<uint32_t, 3> groupsize{{
      workgroup_size[0], workgroup_size[1], workgroup_size[2] }};
  auto it = mPipelines.find(groupsize);
  if (it != mPipelines.end()) {
    return it->second;
  }

  InitPipeline(workgroup_size);

  mPipelines.insert(std::make_pair(groupsize, mComputePipeline));

  return mComputePipeline;
}

void RSoVKernel::run(
    const std::vector<const RSoVAllocation *> &inputAllocations,
    RSoVAllocation *outputAllocation) {
  VkResult res;

  // const uint32_t outLen = outputAllocation ? 1 : 0;

  // InitDescriptorAndPipelineLayouts(inLen, outLen);
  // InitDescriptorPool(inLen, outLen);
  // InitDescriptorSet(inputAllocations, outputAllocation);

  InitDescriptorPool();
  InitDescriptorSet(inputAllocations, outputAllocation);

  uint32_t work_size[3];
  uint32_t workgroup_size[3];
  uint32_t workgroup_count[3];

  getWorkSize(inputAllocations, outputAllocation, work_size);
  getWorkgroupSize(mPhysicalDevice, work_size, workgroup_size, workgroup_count);

  ALOGV("work size: (%u, %u, %u)", work_size[0], work_size[1], work_size[2]);
  ALOGV("work group size: (%u, %u, %u)", workgroup_size[0], workgroup_size[1], workgroup_size[2]);
  ALOGV("work group count: (%u, %u, %u)", workgroup_count[0], workgroup_count[1], workgroup_count[2]);

  VkPipeline pipeline = getPipeline(workgroup_size);

  VkCommandBuffer cmd;

  VkCommandBufferAllocateInfo cmd_info = {
      .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
      .pNext = nullptr,
      .commandPool = mRSoV->getCmdPool(),
      .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
      .commandBufferCount = 1,
  };

  res = vkAllocateCommandBuffers(mDevice, &cmd_info, &cmd);
  rsAssert(res == VK_SUCCESS);

  VkCommandBufferBeginInfo cmd_buf_info = {
      .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
      .pNext = nullptr,
      .flags = 0,
      .pInheritanceInfo = nullptr,
  };

#if 0  // #ifdef HOST_VISIBLE_IMAGE
  ALOGV("contents of image");
  //float *ptr0= (float*)mGlobalAllocations[0]->getImage()->getHostPtr();
  uint8_t *ptr0= (uint8_t*)mGlobalAllocations[0]->getImage()->getHostPtr();
  for (int i = 0; i < 16; i++) {
    //ptr0[i] = (float)i;
    //ALOGV("img[%d] = %g", i, ptr0[i]);
    ALOGV("img[%d] = 0x%02X", i, ptr0[i]);
  }
#endif

  res = vkBeginCommandBuffer(cmd, &cmd_buf_info);
  rsAssert(res == VK_SUCCESS);

#ifdef USE_DEVICE_LOCAL_MEMORY
  for (auto a : mGlobalAllocations) {
    if (a) {
      RSoVBuffer *sharedBuffer = a->getBuffer();
      // TODO: only copy data region. skip metadata
      VkBufferCopy region = { 0, 0, sharedBuffer->getSize() };
      vkCmdCopyBuffer(cmd, sharedBuffer->getVkBuffer(),
                      a->getDeviceLocalBuffer()->getVkBuffer(),
                      1, &region);
    }
  }
#endif  // USE_DEVICE_LOCAL_MEMORY

#ifdef USE_IMAGE
  //for (auto a : mGlobalAllocations) {
  for (uint32_t i = 0; i < 20; i++) {
    auto a = mScript->getGlobalAllocation(i);
    if (a // && a->isBackedByImage()
        ) {
      RSoVBuffer *sharedBuffer = a->getBuffer();
      VkBuffer src = sharedBuffer->getVkBuffer();
      RSoVImage *image = a->getImage();
      VkImage dst = image->getVkImage();
      VkImageLayout layout = image->getImageLayout();
      VkBufferImageCopy region = { 
        // The offset in rsov_allocation_t where real data begins.
        // Only copy data region. Skip metadata, i.e., rsov_type_t.
#if 1
        .bufferOffset = sizeof(rsov_type_t),
        //.bufferRowLength = a->getWidth(),
        .bufferRowLength = 0,
        .bufferImageHeight = rsMax(a->getHeight(), 1U),
        //.bufferImageHeight = 0,
#else
        .bufferOffset = 0,
        .bufferRowLength = 1,
        .bufferImageHeight = 1,
#endif
        .imageSubresource = {
          .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
          .mipLevel = 0,
          .baseArrayLayer = 0,
          .layerCount = 1
        },
        .imageOffset = { 0, 0, 0 },
        .imageExtent = image->getExtent()
        //.imageExtent = {1U,0,0}
      };
      ALOGV("prep cmd to copy buffer to image");
      ALOGV(".bufferOffset=%u", (uint32_t)region.bufferOffset);
      ALOGV(".bufferRowLength=%u", region.bufferRowLength);
      ALOGV(".bufferImageHeight=%u", region.bufferImageHeight);
      ALOGV(".imageExtent=(%u, %u, %u)", region.imageExtent.width,
            region.imageExtent.height, region.imageExtent.depth);
      vkCmdCopyBufferToImage(cmd, src, dst, layout, 1, &region);
    }
  }

#if 0
  // Barrier between the buffer-to-image copy command and dispatch
  VkImageMemoryBarrier barrier = {
    .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
    .pNext = nullptr,
    .oldLayout = VK_IMAGE_LAYOUT_PREINITIALIZED,
    .newLayout = VK_IMAGE_LAYOUT_GENERAL,
    .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
    .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
    .srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT,
    .dstAccessMask = VK_ACCESS_UNIFORM_READ_BIT,
    .image = mGlobalAllocations[0]->getImage()->getVkImage(),
    .subresourceRange ={
      .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
      .baseMipLevel = 0,
      .levelCount = 1,
      .baseArrayLayer = 0,
      .layerCount = 1,
    },
  };
  VkDependencyFlags dependencyFlags = 0;
  // need a memory barrier before result can be used
  vkCmdPipelineBarrier(cmd,
                       VK_PIPELINE_STAGE_TRANSFER_BIT,
                       VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
                       dependencyFlags,
                       0, nullptr,
                       0, nullptr,
                       1, &barrier);
#endif // 0

#endif // USE_IMAGE

#ifdef USE_PUSH_CONSTANTS_FOR_GLOBALS
  if (uint32_t size = mScript->getGlobalSize()) {
    rsAssert( __GPUBlock != nullptr);
    vkCmdPushConstants(cmd, mPipelineLayout, VK_SHADER_STAGE_COMPUTE_BIT,
                       0, size, __GPUBlock);
  }
#endif

  vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline);

  vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, mPipelineLayout,
                          0, mDescSet.size(), mDescSet.data(), 0, nullptr);

  vkCmdDispatch(cmd, workgroup_count[0], workgroup_count[1],
                workgroup_count[2]);

#ifdef USE_DEVICE_LOCAL_MEMORY
  for (auto a : mGlobalAllocations) {
    if (a) {
      RSoVBuffer *sharedBuffer = a->getBuffer();
      // TODO: only copy data region. skip metadata
      VkBufferCopy region = { 0, 0, sharedBuffer->getSize() };
      vkCmdCopyBuffer(cmd, a->getDeviceLocalBuffer()->getVkBuffer(),
                      sharedBuffer->getVkBuffer(), 1, &region);
    }
  }
#endif  // USE_DEVICE_LOCAL_MEMORY

  res = vkEndCommandBuffer(cmd);
  assert(res == VK_SUCCESS);

  VkSubmitInfo submit_info = {
      .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
      .commandBufferCount = 1,
      .pCommandBuffers = &cmd,
  };

  VkFence fence;

  VkFenceCreateInfo fenceInfo = {
      .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
      .pNext = nullptr,
      .flags = 0,
  };

  vkCreateFence(mDevice, &fenceInfo, NULL, &fence);

  VkQueue queue = mRSoV->getQueue();

  if (outputAllocation) {
    if (auto *chain = outputAllocation->getSwapchain()) {
      queue = chain->getQueue();
    }
  }

  vkQueueSubmit(queue, 1, &submit_info, fence);

  // Make sure command buffer is finished
  do {
    res = vkWaitForFences(mDevice, 1, &fence, VK_TRUE, 100000);
  } while (res == VK_TIMEOUT);

  rsAssert(res == VK_SUCCESS);

#if 0  // #ifdef HOST_VISIBLE_IMAGE
  ALOGV("contents of image after");
  //float *ptr= (float*)mGlobalAllocations[0]->getImage()->getHostPtr();
  uint8_t *ptr= (uint8_t*)mGlobalAllocations[0]->getImage()->getHostPtr();
#if 0
  auto *a = mGlobalAllocations[0];
  const uint32_t width = a->getWidth();
  const uint32_t height = a->getHeight();
  const uint32_t depth = a->getDepth();
  const uint32_t elemSize = a->getRSoVType()->element_size;
  const uint32_t bytes = width * height * depth * elemSize;
#endif
  for (uint32_t i = 0; i < 36; i++) {
    //ALOGV("img[%d] = %g", i, ptr[i]);
    ALOGV("img[%u] = 0x%02X", i, ptr[i]);
  }
#endif

  vkDestroyFence(mDevice, fence, NULL);

  // TODO: shall we reuse command buffers?
  VkCommandBuffer cmd_bufs[] = {cmd};
  vkFreeCommandBuffers(mDevice, mRSoV->getCmdPool(), 1, cmd_bufs);

  // vkDestroyPipeline(mDevice, mComputePipeline, nullptr);

  vkFreeDescriptorSets(mDevice, mDescPool, NUM_DESCRIPTOR_SETS,
                       mDescSet.data());
  vkDestroyDescriptorPool(mDevice, mDescPool, nullptr);
}

}  // namespace rsov
}  // namespace renderscript
}  // namespace android

using android::renderscript::Allocation;
using android::renderscript::Context;
using android::renderscript::Element;
using android::renderscript::ObjectBase;
using android::renderscript::RsdCpuReference;
using android::renderscript::Script;
using android::renderscript::ScriptC;
using android::renderscript::rs_script;
using android::renderscript::rsov::RSoVContext;
using android::renderscript::rsov::RSoVScript;
using android::renderscript::rsov::compileBitcode;

bool rsovScriptInit(const Context *rsc, ScriptC *script, char const *resName,
                    char const *cacheDir, uint8_t const *bitcode,
                    size_t bitcodeSize, uint32_t flags) {
  RSoVHal *hal = static_cast<RSoVHal *>(rsc->mHal.drv);

  std::unique_ptr<bcinfo::MetadataExtractor> bitcodeMetadata(
      new bcinfo::MetadataExtractor((const char *)bitcode, bitcodeSize));
  if (!bitcodeMetadata || !bitcodeMetadata->extract()) {
    ALOGE("Could not extract metadata from bitcode from %s", resName);
    return false;
  }

  std::vector<uint8_t> modifiedBitcode;
  auto spvWords = compileBitcode(resName, cacheDir, (const char *)bitcode,
                                 bitcodeSize, modifiedBitcode);
  if (!spvWords.empty() && !modifiedBitcode.empty()) {
    RSoVScript *rsovScript = new RSoVScript(hal->mRSoV, std::move(spvWords),
                                            bitcodeMetadata.release());
    if (rsovScript) {
      std::string modifiedResName(resName);
      modifiedResName.append("_modified");
      RsdCpuReference::CpuScript *cs = hal->mCpuRef->createScript(
          script, modifiedResName.c_str(), cacheDir, modifiedBitcode.data(),
          modifiedBitcode.size(), flags);
      if (cs != nullptr) {
        cs->populateScript(script);
        rsovScript->setCpuScript(cs);
        RSoVScript::initScriptOnRSoV(script, rsovScript);
        return true;
      }
    }
  }

  ALOGD("Failed creating an RSoV script for %s", resName);
  // Fall back to CPU driver instead

  std::unique_ptr<RsdCpuReference::CpuScript> cs(hal->mCpuRef->createScript(
      script, resName, cacheDir, bitcode, bitcodeSize, flags));
  if (cs == nullptr) {
    ALOGE("Failed creating a CPU script %p for %s (%p)", cs.get(), resName,
          script);
    return false;
  }
  cs->populateScript(script);

  RSoVScript::initScriptOnCpu(script, cs.release());

  return true;
}

bool rsovInitIntrinsic(const Context *rsc, Script *s, RsScriptIntrinsicID iid,
                       Element *e) {
  RSoVHal *dc = (RSoVHal *)rsc->mHal.drv;
  RsdCpuReference::CpuScript *cs = dc->mCpuRef->createIntrinsic(s, iid, e);
  if (cs == nullptr) {
    return false;
  }
  s->mHal.drv = cs;
  cs->populateScript(s);
  return true;
}

void rsovScriptInvokeForEach(const Context *rsc, Script *s, uint32_t slot,
                             const Allocation *ain, Allocation *aout,
                             const void *usr, size_t usrLen,
                             const RsScriptCall *sc) {
  if (ain == nullptr) {
    rsovScriptInvokeForEachMulti(rsc, s, slot, nullptr, 0, aout, usr, usrLen,
                                 sc);
  } else {
    const Allocation *ains[1] = {ain};

    rsovScriptInvokeForEachMulti(rsc, s, slot, ains, 1, aout, usr, usrLen, sc);
  }
}

void rsovScriptInvokeForEachMulti(const Context *rsc, Script *s, uint32_t slot,
                                  const Allocation **ains, size_t inLen,
                                  Allocation *aout, const void *usr,
                                  size_t usrLen, const RsScriptCall *sc) {
  RsdCpuReference::CpuScript *cs = (RsdCpuReference::CpuScript *)s->mHal.drv;
  cs->invokeForEach(slot, ains, inLen, aout, usr, usrLen, sc);
}

int rsovScriptInvokeRoot(const Context *dc, Script *s) {
  RsdCpuReference::CpuScript *cs = (RsdCpuReference::CpuScript *)s->mHal.drv;
  return cs->invokeRoot();
}

void rsovScriptInvokeInit(const Context *dc, Script *s) {
  RsdCpuReference::CpuScript *cs = (RsdCpuReference::CpuScript *)s->mHal.drv;
  cs->invokeInit();
}

void rsovScriptInvokeFreeChildren(const Context *dc, Script *s) {
  RsdCpuReference::CpuScript *cs = (RsdCpuReference::CpuScript *)s->mHal.drv;
  cs->invokeFreeChildren();
}

void rsovScriptInvokeFunction(const Context *dc, Script *s, uint32_t slot,
                              const void *params, size_t paramLength) {
  RsdCpuReference::CpuScript *cs = (RsdCpuReference::CpuScript *)s->mHal.drv;
  cs->invokeFunction(slot, params, paramLength);
}

void rsovScriptInvokeReduce(const Context *dc, Script *s, uint32_t slot,
                            const Allocation **ains, size_t inLen,
                            Allocation *aout, const RsScriptCall *sc) {
  RsdCpuReference::CpuScript *cs = (RsdCpuReference::CpuScript *)s->mHal.drv;
  cs->invokeReduce(slot, ains, inLen, aout, sc);
}

void rsovScriptSetGlobalVar(const Context *dc, const Script *s, uint32_t slot,
                            void *data, size_t dataLength) {
  RsdCpuReference::CpuScript *cs = (RsdCpuReference::CpuScript *)s->mHal.drv;
  cs->setGlobalVar(slot, data, dataLength);
}

void rsovScriptGetGlobalVar(const Context *dc, const Script *s, uint32_t slot,
                            void *data, size_t dataLength) {
  RsdCpuReference::CpuScript *cs = (RsdCpuReference::CpuScript *)s->mHal.drv;
  cs->getGlobalVar(slot, data, dataLength);
}

void rsovScriptSetGlobalVarWithElemDims(
    const Context *dc, const Script *s, uint32_t slot, void *data,
    size_t dataLength, const android::renderscript::Element *elem,
    const uint32_t *dims, size_t dimLength) {
  RsdCpuReference::CpuScript *cs = (RsdCpuReference::CpuScript *)s->mHal.drv;
  cs->setGlobalVarWithElemDims(slot, data, dataLength, elem, dims, dimLength);
}

void rsovScriptSetGlobalBind(const Context *dc, const Script *s, uint32_t slot,
                             Allocation *data) {
  RsdCpuReference::CpuScript *cs = (RsdCpuReference::CpuScript *)s->mHal.drv;
  cs->setGlobalBind(slot, data);
}

void rsovScriptSetGlobalObj(const Context *dc, const Script *s, uint32_t slot,
                            ObjectBase *data) {
  RsdCpuReference::CpuScript *cs = (RsdCpuReference::CpuScript *)s->mHal.drv;
  cs->setGlobalObj(slot, data);
}

void rsovScriptDestroy(const Context *dc, Script *s) {
  RsdCpuReference::CpuScript *cs = (RsdCpuReference::CpuScript *)s->mHal.drv;
  delete cs;
  s->mHal.drv = nullptr;
}

Allocation *rsovScriptGetAllocationForPointer(
    const android::renderscript::Context *dc,
    const android::renderscript::Script *sc, const void *ptr) {
  RsdCpuReference::CpuScript *cs = (RsdCpuReference::CpuScript *)sc->mHal.drv;
  return cs->getAllocationForPointer(ptr);
}

void rsovScriptUpdateCachedObject(const Context *rsc, const Script *script,
                                  rs_script *obj) {
  obj->p = script;
#ifdef __LP64__
  obj->unused1 = nullptr;
  obj->unused2 = nullptr;
  obj->unused3 = nullptr;
#endif
}
