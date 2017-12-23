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

#include "PackUnpackSPIRITPass.h"

#include "spirit.h"
#include "transformer.h"

namespace android {
namespace spirit {

class PackUnpackTransformer : public Transformer {
public:
  PackUnpackTransformer() {}

  std::vector<uint32_t> runAndSerialize(Module *module, int *error) override {
    // This function definition will not be needed, if this is all it does.

    return Transformer::runAndSerialize(module, error);
  }

  Instruction *transform(BitcastInst *cast) {
    // Check result type. If it is not v4uchar, nothing to do here.
    Instruction *result_type = cast->mResultType.mInstruction;
    if (result_type->getOpCode() != OpTypeVector) {
      return cast;
    }

    TypeVectorInst *vec_type = reinterpret_cast<TypeVectorInst *>(result_type);
    // TODO: Anything to check about vector width?
    // For now, only deal with/assume 4-wide vectors.
    Instruction *comp_type = vec_type->mOperand1.mInstruction;
    if (comp_type->getOpCode() != OpTypeInt) {
      return cast;
    }

    TypeIntInst *int_type = reinterpret_cast<TypeIntInst *>(comp_type);
    if (int_type->mOperand1 != 8) {
      return cast;
    }

    // Then check the source operand type. If it is not an int, nothing to do
    // here either.
    Instruction *opnd = cast->mOperand1.mInstruction;
    if (opnd->getResultType()->getOpCode() != OpTypeInt) {
      return cast;
    }

    // Now that source and destination types have been confirmed, replace
    // the cast with the following instruction sequence.

    GlobalSection *gs = getGlobalSection();
    auto UIntTy = gs->getIntType(32, false);
    auto ConstUInt255 = gs->getConstant(UIntTy, 255);
    auto ConstUInt8 = gs->getConstant(UIntTy, 8);
    auto UCharTy = gs->getIntType(8, false);
    auto UChar4Ty = gs->getVectorType(UCharTy, 4);
    auto Zero = gs->getConstant(UCharTy, 0);
    ConstantInst *components[] = { Zero, Zero, Zero, Zero };
    auto AllZeroUChar4 = gs->getConstantComposite(UChar4Ty, components, 4);

    auto t = opnd;
    Instruction *v = AllZeroUChar4;
    for (int i = 0; i < 4; i++) {
      auto comp_uint = B.MakeBitwiseAnd(UIntTy, t, ConstUInt255);
      insert(comp_uint);

      auto comp = B.MakeBitcast(UCharTy, comp_uint);
      insert(comp);

      v = B.MakeCompositeInsert(UChar4Ty, comp, v, {i});
      if (i==3) {
        v->setId(cast->getId());
      }
      insert(v);

      if (i < 3) {
        t = B.MakeShiftRightLogical(UIntTy, t, ConstUInt8);
        insert(t);
      }
    }

    return nullptr;
  }

  Instruction *transform(StoreInst *store) {
    // TODO: Check pointer type as well. Make sure it is a ptr to uchar4

    // Check value type. If it is not v4uchar, nothing to do here.
    Instruction *opnd = store->mOperand2.mInstruction;
    Instruction *opnd_type = opnd->getResultType();
    if (opnd_type->getOpCode() != OpTypeVector) {
      return store;
    }

    TypeVectorInst *vec_type = reinterpret_cast<TypeVectorInst *>(opnd_type);
    // TODO: Anything to check about vector width?
    // For now, only deal with/assume 4-wide vectors.
    Instruction *comp_type = vec_type->mOperand1.mInstruction;
    if (comp_type->getOpCode() != OpTypeInt) {
      return store;
    }

    TypeIntInst *int_type = reinterpret_cast<TypeIntInst *>(comp_type);
    if (int_type->mOperand1 != 8) {
      return store;
    }

    // Replace the store with the following instruction sequence.

    GlobalSection *gs = getGlobalSection();
    auto UIntTy = gs->getIntType(32, false);
    auto ConstUInt8 = gs->getConstant(UIntTy, 8);

    auto comp = B.MakeCompositeExtract(UIntTy, opnd, {3});
    insert(comp);

    Instruction *partial_sum = B.MakeShiftLeftLogical(UIntTy, comp, ConstUInt8);
    insert(partial_sum);

    for(int i = 2; i >= 0; i--) {
      auto comp = B.MakeCompositeExtract(UIntTy, opnd, {i});
      insert(comp);

      // TODO: Try bitwise or instead
      partial_sum = B.MakeIAdd(UIntTy, partial_sum, comp);
      insert(partial_sum);

      if (i>0) {
        partial_sum = B.MakeShiftLeftLogical(UIntTy, partial_sum, ConstUInt8);
        insert(partial_sum);
      }
    }

    return B.MakeStore(store->mOperand1, partial_sum, store->mOperand3);
  }

private:
  Builder B;
}; // class PackUnpackTransformer

} // namespace spirit
} // namespace android

namespace rs2spirv {

android::spirit::Pass *CreatePackUnpackSPIRITPass() {
  return new android::spirit::PackUnpackTransformer();
}

} // namespace rs2spirv
