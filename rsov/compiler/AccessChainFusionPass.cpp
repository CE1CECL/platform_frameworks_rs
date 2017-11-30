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

#include "AccessChainFusionPass.h"

#include "spirit.h"
#include "transformer.h"

namespace android {
namespace spirit {

namespace {

class AccessChainFusionBase : public Transformer {
public:
  AccessChainFusionBase() : mFirstAccess(nullptr) {}

#define HANDLE_INSTRUCTION(OPCODE, INST_CLASS)                          \
  Instruction *transform(INST_CLASS *inst) override {                   \
    if (mFirstAccess) {                                                 \
      insert(mFirstAccess);                                             \
    }                                                                   \
    mFirstAccess = nullptr;                                             \
    return inst;                                                        \
  }
#include "instruction_dispatches_generated.h"
#undef HANDLE_INSTRUCTION

protected:
  // TODO: this handles two consecutive OpInBoundsAccessChain instructions.
  // For more than two, we should use a stack here.
  InBoundsAccessChainInst *mFirstAccess;
};

class AccessChainFusion : public AccessChainFusionBase {
public:
  AccessChainFusion() : AccessChainFusionBase() {}

  // TODO: handle other types of access chain instructions
  Instruction *transform(InBoundsAccessChainInst *access) override {
    if (!mFirstAccess) {
      mFirstAccess = access;
      return nullptr;
    }

    if (access->mOperand1.mInstruction == mFirstAccess) {
      // Do not modify-and-reuse mFirstAccess or accee, because the word count
      // filed in the instruction would end up with the outdated value.
      auto fused = mBuilder.MakeInBoundsAccessChain(
          access->mResultType,
          mFirstAccess->mOperand1);
      fused->mOperand2.insert(fused->mOperand2.end(),
                               mFirstAccess->mOperand2.begin(),
                               mFirstAccess->mOperand2.end());
      fused->mOperand2.insert(fused->mOperand2.end(),
                               access->mOperand2.begin(),
                               access->mOperand2.end());
      fused->setId(access->getId());
      mFirstAccess = nullptr;
      return fused;
    }

    insert(mFirstAccess);
    mFirstAccess = access;

    return nullptr;
  }

private:
  Builder mBuilder;
};


}  // anonymous namespace

}  // namespace spirit
}  // namespace android

namespace rs2spirv {

android::spirit::Pass *CreateAccessChainFusionPass(void) {
  return new android::spirit::AccessChainFusion();
}

} // namespace rs2spirv
