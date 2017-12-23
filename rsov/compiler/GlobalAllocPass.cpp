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

#include "GlobalAllocPass.h"

#include "Context.h"
#include "RSAllocationUtils.h"

#include "llvm/IR/DerivedTypes.h"
#include "llvm/IR/GlobalVariable.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Module.h"
#include "llvm/Pass.h"
#include "llvm/Support/Debug.h"
#include "llvm/Support/raw_ostream.h"

#define DEBUG_TYPE "rs2spirv-global-alloc"

using namespace llvm;

namespace rs2spirv {

namespace {

/*
 * 1. Find all global variables of rs_allocation type
 * 2. Create a global variable of type rsov_allocation for each of type
 *    rs_allocation
 * 3. Create a map from each global rs_allocation variable to its counterpart
 *    of type rsov_allocation
 * 4. Replace each call of rsAllocationGetDimX() on a global rs_allocation
 *    variable to a call of rsovAllocationGetDimX() on its counterpart of type
 *    rsov_allocation
 *
 * In a following SPIRIT pass, lower rsovAllocationGetDim() calls into SPIR-V
 * instructions.
 */

class GlobalAllocPass : public ModulePass {
public:
  static char ID;
  GlobalAllocPass() : ModulePass(ID) {}

  const char *getPassName() const override { return "GlobalAllocPass"; }

  bool runOnModule(Module &M) override {
    DEBUG(dbgs() << "RS2SPIRVGlobalAllocPass\n");
    DEBUG(M.dump());

    getRSAllocationInfo(M, mAllocs);

    if (mAllocs.empty()) {
      return false; // Module not modified.
    }

    SmallVector<RSAllocationCallInfo, 8> Calls;
    getRSAllocAccesses(mAllocs, Calls);

    CreateRSoVAllocations(M);

    Context &RS2SPIRVCtxt = Context::getInstance();
    for (const auto &A : mAllocs) {
      const char *name = A.VarName.c_str();
      RS2SPIRVCtxt.setReadOnlyFlag(name, A.IsReadOnly());
    }

    // Lower the found accessors
    for (auto &C : Calls) {
      assert((C.Kind == RSAllocAccessKind::DIMX ||
              C.Kind == RSAllocAccessKind::GEA ||
              C.Kind == RSAllocAccessKind::SEA) &&
             "Unsupported type of accessor call types");
      solidifyRSAllocAccess(M, C);
    }

    // Return true, as the pass modifies module.
    DEBUG(dbgs() << "RS2SPIRVGlobalAllocPass end\n");
    return true;
  }

private:
  StructType *GetRSoVAllocationType(LLVMContext &C,
                                    const bool ReadOnly,
                                    llvm::Optional<std::string> ElementTypeName,
                                    llvm::Type *ElementType) {
    StringRef AllocTypeName(ReadOnly ? "__rsov_allocation_readonly" : "__rsov_allocation");

    if (!ElementType) {
      ElementType = Type::getInt8Ty(C);
    } else {
      if (auto *VT = llvm::dyn_cast<VectorType>(ElementType)) {
        if (auto *IntTy = llvm::dyn_cast<IntegerType>(VT->getElementType())) {
          if (IntTy->getBitWidth() == 8) {
            ElementType = Type::getInt32Ty(C);
          }
        }
      }
      AllocTypeName = StringRef(Twine(AllocTypeName).concat("_").
                                concat(*ElementTypeName).str());
    }

    auto it = mRSoVAllocTypes.find(StringRef(AllocTypeName));

    if (it != mRSoVAllocTypes.end()) {
      return it->second;
    }

    Type *ArrType = ArrayType::get(ElementType, 0);
    Type *IntType = Type::getInt32Ty(C);

    Type *Elements[] = {
      IntType, // num_dim
      IntType, // dim 0
      IntType, // dim 1
      IntType, // dim 2
      IntType, // dim 3
      IntType, // element size in bytes
      IntType, // reserved
      IntType, // reserved
      ArrType  // data
    };

    StructType *RSoVAllocationType =
      StructType::create(Elements, AllocTypeName.str());

    mRSoVAllocTypes.insert(std::make_pair(AllocTypeName, RSoVAllocationType));

    return RSoVAllocationType;
  }

  // Assuming Allocs is not empty
  void CreateRSoVAllocations(Module &M) {
    for (auto &A : mAllocs) {
      Type *type = GetRSoVAllocationType(M.getContext(),
                                         A.ReadOnly,
                                         A.RSElementTypeName,
                                         A.ElementType);
      Twine name(A.VarName);
      A.RSoVGlobalVar = new GlobalVariable(M,     // Module
                                           type,  // rsov_allocation type
                                           false, // isConstant
                                           GlobalValue::CommonLinkage,
                                           0, // Initializer
                                           A.ReadOnly ?
                                           name.concat(".$ro.$rsov") :
                                           name.concat(".$rsov"));
    }
  }

  // TODO: Is this necessary?
  bool solidifyRSAllocAccess(Module &M, RSAllocationCallInfo CallInfo) {
    DEBUG(dbgs() << "solidifyRSAllocAccess " << CallInfo.RSAlloc.VarName
                 << '\n');
    auto *FCall = CallInfo.FCall;
    auto *Fun = FCall->getCalledFunction();
    assert(Fun);

    llvm::StringRef OldName(Fun->getName());
    DEBUG(dbgs() << "Old name: " << OldName.str() << "\n");

    size_t FirstArgStart = OldName.find("13rs_allocation");
    size_t FirstArgEnd = FirstArgStart + 15;
    DEBUG(dbgs() << "pos of 1st arg start: " << FirstArgStart << "\n");
    DEBUG(dbgs() << "pos of 1st arg end: " << FirstArgEnd << "\n");

    llvm::StringRef LeftPart(OldName.substr(0, FirstArgStart));
    llvm::StringRef RightPart(OldName.substr(FirstArgEnd));

    DEBUG(dbgs() << "Left: " << LeftPart.str() << '\n');
    DEBUG(dbgs() << "Right: " << RightPart.str() << '\n');

    std::string NewName = llvm::Twine(LeftPart).concat("15rsov_allocation").
      concat(RightPart).str();
    DEBUG(dbgs() << "New name: " << NewName << "\n");

    Function *NewF;

    auto it = mRSoVAllocFunctions.find(NewName);
    if (it != mRSoVAllocFunctions.end()) {
      DEBUG(dbgs() << "Found declaration of " << NewName << '\n');
      NewF = it->second;
      FCall->setCalledFunction(NewF);
      FCall->setArgOperand(0, CallInfo.RSAlloc.RSoVGlobalVar);

      return true;
    }

    DEBUG(dbgs() << "Failed to find declaration of " << NewName << '\n');

    Type *RSoVAllocTy = GetRSoVAllocationType(
        M.getContext(),
        CallInfo.RSAlloc.ReadOnly,
        CallInfo.RSElementTyName, CallInfo.ElementType);

    auto *FT = Fun->getFunctionType();
    std::vector<Type*> ParamTypes(FT->param_begin(), FT->param_end());
    ParamTypes[0] = RSoVAllocTy;
    auto *NewFT = FunctionType::get(Fun->getReturnType(), ParamTypes, false);

    NewF = Function::Create(NewFT, Function::ExternalLinkage,
                            NewName, &M);
    NewF->setAttributes(Fun->getAttributes());
    mRSoVAllocFunctions.insert(std::make_pair(NewName, NewF));

    FCall->setCalledFunction(NewF);
    FCall->setArgOperand(0, CallInfo.RSAlloc.RSoVGlobalVar);

    return true;
  }

  SmallVector<RSAllocationInfo, 8> mAllocs;
  StringMap<StructType*> mRSoVAllocTypes;
  StringMap<Function*> mRSoVAllocFunctions;
};

// A simple pass to remove all global allocations forcibly
class RemoveAllGlobalAllocPass : public ModulePass {
public:
  static char ID;
  RemoveAllGlobalAllocPass() : ModulePass(ID) {}
  const char *getPassName() const override {
    return "RemoveAllGlobalAllocPass";
  }

  bool runOnModule(Module &M) override {
    DEBUG(dbgs() << "RemoveAllGlobalAllocPass\n");
    DEBUG(M.dump());

    SmallVector<GlobalVariable *, 8> GlobalAllocs;
    const bool CollectRes = collectGlobalAllocs(M, GlobalAllocs);
    if (!CollectRes)
      return false; // Module not modified.
    // Remove global allocations
    for (auto *G : GlobalAllocs) {
      G->eraseFromParent();
    }
    DEBUG(dbgs() << "RemoveAllGlobalAllocPass end\n");
    DEBUG(M.dump());
    // Return true, as the pass modifies module.
    return true;
  }

private:
  bool collectGlobalAllocs(Module &M,
                           SmallVectorImpl<GlobalVariable *> &GlobalAllocs) {
    for (auto &GV : M.globals()) {
      if (!isRSAllocation(GV))
        continue;

      DEBUG(GV.dump());
      GlobalAllocs.push_back(&GV);
    }

    return !GlobalAllocs.empty();
  }
};
} // namespace

char GlobalAllocPass::ID = 0;
char RemoveAllGlobalAllocPass::ID = 0;

ModulePass *createGlobalAllocPass() { return new GlobalAllocPass(); }
ModulePass *createRemoveAllGlobalAllocPass() {
  return new RemoveAllGlobalAllocPass();
}

} // namespace rs2spirv
