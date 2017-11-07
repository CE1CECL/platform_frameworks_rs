/*
 * Copyright 2017, The Android Open Source Project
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

#include "transformer.h"

#include "module.h"

namespace android {
namespace spirit {

Module *Transformer::run(Module *module, int *error) {
  auto words = runAndSerialize(module, error);
  return Deserialize<Module>(words);
}

std::vector<uint32_t> Transformer::runAndSerialize(Module *m, int *error) {
  mModule = m;

  mGlobals = m->getGlobalSection();

  mStream = mStreamFinal.get();
  m->SerializeHeader(*mStream);
  m->accept(this);

  mNewGlobals->Serialize(*mStreamFinal);
  auto output = mStreamFinal->getWords();

  auto functions = mStreamFunctions->getWords();
  output.insert(output.end(), functions.begin(), functions.end());

  if (error) {
    *error = 0;
  }

  return output;
}

void Transformer::insert(Instruction *inst) {
  // TODO: warn on nullptr inst
  inst->Serialize(*mStream);
}

void Transformer::visit(GlobalSection *globals) {
  std::vector<Instruction *> worklist;

  std::unique_ptr<IVisitor> v(CreateInstructionVisitor(
      [&worklist](Instruction *inst) -> void { worklist.push_back(inst); }));
  v->visit(globals);

  WordStream *oldStream = mStream;
  mStream = mStreamGlobals.get();
  for (Instruction *inst : worklist) {
    inst->dump();
    switch (inst->getOpCode()) {
#define HANDLE_INSTRUCTION(OPCODE, INST_CLASS)                                 \
  case OPCODE:                                                                 \
    visit(static_cast<INST_CLASS *>(inst));                                    \
    break;
#include "const_inst_dispatches_generated.h"
#include "type_inst_dispatches_generated.h"
#undef HANDLE_INSTRUCTION
    case OpUndef:
      visit(static_cast<UndefInst *>(inst));
      break;
    case OpVariable:
      visit(static_cast<VariableInst *>(inst));
      break;
    }
  }
  std::unique_ptr<InputWordStream> NewGlobalStream(
      InputWordStream::Create(mStreamGlobals->getWords()));

  mGlobals = Deserialize<GlobalSection>(*NewGlobalStream);
  mNewGlobals.reset(mGlobals);
  mStream = oldStream;
}

#define HANDLE_INSTRUCTION(OPCODE, INST_CLASS)                                 \
  void Transformer::visit(INST_CLASS *inst) {                                  \
    if (Instruction *transformed = transform(inst)) {                          \
      transformed->Serialize(*mStream);                                        \
      const auto &decors = transformed->getAnnotations();                      \
      for (auto *decor : decors) {                                             \
        decor->Serialize(*mStreamFinal);                                       \
      }                                                                        \
    }                                                                          \
  }
#include "instruction_dispatches_generated.h"
#undef HANDLE_INSTRUCTION

} // namespace spirit
} // namespace android
