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
  GAAccessorTransformer() {}

  std::vector<uint32_t> runAndSerialize(Module *module, int *error) override {
    std::stringstream ss;
    // TODO: define this string in a central place
    ss << ".rsov.ReadOnlyGlobalAllocations:";
    auto &RS2SPIRVCtxt = rs2spirv::Context::getInstance();
    for (const bool readOnly : RS2SPIRVCtxt.getReadOnlyGlobalAllocFlags())  {
      ss << (readOnly ? 1 : 0) << ';';
    }
    module->addString(ss.str().c_str());

    return Transformer::runAndSerialize(module, error);
  }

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

  Instruction *transform(TypePointerInst *pointerType) {
    const auto &RS2SPIRVCtxt = rs2spirv::Context::getInstance();
    if ( ! RS2SPIRVCtxt.getFlagUsingImages() ) {
      return pointerType;
    }

    Instruction *pointeeType = pointerType->mOperand2.mInstruction;
    const char *pointeeName = getModule()->lookupNameByInstruction(pointeeType);

    if (pointeeName &&
        !strncmp(pointeeName, "__rsov_allocation_readonly", 26)) {
      pointerType->mOperand1 = StorageClass::UniformConstant;
    }

    return pointerType;
  }

  Instruction *transform(TypeStructInst *StructTy) {
    const char *name = getModule()->lookupNameByInstruction(StructTy);
    if (!name || strncmp(name, "__rsov_allocation", 17)) {
      return StructTy;
    }

    const auto &RS2SPIRVCtxt = rs2spirv::Context::getInstance();
    if (RS2SPIRVCtxt.getFlagUsingImages() &&
        !strncmp(name, "__rsov_allocation_readonly", 26)) {
      auto *dataArrayType = static_cast<TypeArrayInst *>(StructTy->mOperand1[8].mInstruction);
      //auto *vectorType = static_cast<TypeVectorInst *>(dataArrayType->mOperand1.mInstruction);
      //auto *ComponentType = vectorType->mOperand1.mInstruction;
      auto *sampledType = dataArrayType->mOperand1.mInstruction;
      GlobalSection *gs = getGlobalSection();
      auto *ImageType = gs->getImageType(sampledType, //ComponentType,
                                         Dim::Dim3D,
                                         0,  // Non-depth image
                                         0,  // Non-arrayed
                                         0,  // Single-sampled
                                         1,  // Sampled
                                         ImageFormat::Unknown,
                                         nullptr  /*qualifer*/);
      insert(ImageType);
      auto *SampledImageType = gs->getSampledImageType(ImageType);
      SampledImageType->setId(StructTy->getId());
      return SampledImageType;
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

      const auto &RS2SPIRVCtxt = rs2spirv::Context::getInstance();
      uint32_t slot;
      if (name.size() > suffixReadOnly.size() &&
          !name.compare(name.size() - suffixReadOnly.size(), suffixReadOnly.size(),
                        suffixReadOnly)) {
        if (RS2SPIRVCtxt.getFlagUsingImages()) {
          var->mOperand1 = StorageClass::UniformConstant;
          var->decorate(Decoration::NonWritable);
        }
        slot = RS2SPIRVCtxt.getSlotForExportVar(
            name.substr(0, name.size() - suffixReadOnly.size()).c_str());
      } else {
        slot = RS2SPIRVCtxt.getSlotForExportVar(
            name.substr(0, name.size() - suffix.size()).c_str());
      }

      // Binding # = Slot # + 2
      var->decorate(Decoration::Binding)->addExtraOperand(slot + 2);
    }

    return var;
  }

private:
  static const std::string &suffix;
  static const std::string &suffixReadOnly;
};

const std::string &GAAccessorTransformer::suffix = ".$rsov";
const std::string &GAAccessorTransformer::suffixReadOnly = ".$ro.$rsov";

} // namespace spirit
} // namespace android

namespace rs2spirv {

android::spirit::Pass *CreateGAPass(void) {
  return new android::spirit::GAAccessorTransformer();
}

} // namespace rs2spirv
