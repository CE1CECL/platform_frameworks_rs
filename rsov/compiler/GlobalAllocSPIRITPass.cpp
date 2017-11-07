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

#include "GlobalAllocSPIRITPass.h"

#include "Context.h"
#include "spirit.h"
#include "transformer.h"

#include <sstream>
#include <string>

namespace android {
namespace spirit {

class GAAccessorTransformer : public Transformer {
public:
  GAAccessorTransformer()  : mNextBinding(2) {}

  Instruction *transform(TypeArrayInst *array) {
    ConstantInst *length =
        static_cast<ConstantInst *>(array->mOperand2.mInstruction);
    if (length->mOperand1.longValue > 0) {
      return array;
    }

    Instruction *ElemTy = array->mOperand1.mInstruction;
    TypeRuntimeArrayInst *RTArrTy =
        getGlobalSection()->getRuntimeArrayType(ElemTy);

    RTArrTy->setId(array->getId());

    const size_t stride = getModule()->getSize(ElemTy);
    RTArrTy->decorate(Decoration::ArrayStride)->addExtraOperand(stride);

    return RTArrTy;
  }

  Instruction *transform(TypeStructInst *StructTy) {
    const char *name = getModule()->lookupNameByInstruction(StructTy);
    if (!name || strncmp(name, "__rsov_allocation", 17)) {
      return StructTy;
    }

    StructTy->decorate(Decoration::BufferBlock);
    StructTy->memberDecorate(0, Decoration::Offset)->addExtraOperand(0);
    StructTy->memberDecorate(1, Decoration::Offset)->addExtraOperand(4);
    StructTy->memberDecorate(2, Decoration::Offset)->addExtraOperand(8);
    StructTy->memberDecorate(3, Decoration::Offset)->addExtraOperand(12);
    StructTy->memberDecorate(4, Decoration::Offset)->addExtraOperand(16);
    StructTy->memberDecorate(5, Decoration::Offset)->addExtraOperand(20);
    StructTy->memberDecorate(6, Decoration::Offset)->addExtraOperand(24);
    StructTy->memberDecorate(7, Decoration::Offset)->addExtraOperand(28);
    StructTy->memberDecorate(8, Decoration::Offset)->addExtraOperand(32);

    return StructTy;
  }

  Instruction *transform(VariableInst *var) {
    const char *name_cstr = getModule()->lookupNameByInstruction(var);

    if (!name_cstr) {
      return var;
    }

    const std::string &name(name_cstr);

    if (name.size() > suffix.size() &&
        !name.compare(name.size() - suffix.size(), suffix.size(), suffix)) {
      var->decorate(Decoration::DescriptorSet)->addExtraOperand(0);
      var->decorate(Decoration::Binding)->addExtraOperand(mNextBinding++);
    }

    return var;
  }

private:
  static const std::string &suffix;
  uint32_t mNextBinding;
};

const std::string &GAAccessorTransformer::suffix = ".$rsov";

} // namespace spirit
} // namespace android

namespace rs2spirv {

android::spirit::Pass *CreateGAPass(void) {
  return new android::spirit::GAAccessorTransformer();
}

} // namespace rs2spirv
