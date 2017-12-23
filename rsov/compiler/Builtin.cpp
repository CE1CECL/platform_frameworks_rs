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

#include "Builtin.h"

#include "Context.h"
#include "spirit.h"
#include "transformer.h"

#include "cxxabi.h"
#include <stdint.h>

#include <map>
#include <string>
#include <vector>

namespace android {
namespace spirit {

namespace {

Instruction *translateClamp(const char *name, const FunctionCallInst *call,
                            Transformer *tr, Builder *b, Module *m) {
  std::cerr << "translating " << name << call->getId() << '\n';

  int width;
  if (!strncmp(name + 8, "Dv", 2)) {
    width = name[10] - '0';
    if (width < 2 || width > 4) {
      std::cerr << "invlaid vector width " << width << '\n';
      return nullptr;
    }
  } else if (!strncmp(name + 16, "Dv", 2)) {
    width = name[18] - '0';
    if (width < 2 || width > 4) {
      std::cerr << "invlaid vector width " << width << '\n';
      return nullptr;
    }
  } else {
    width = 1;
  }

  std::cerr << "vector width " << width << '\n';

  uint32_t extOpCode = 0;
  switch (name[strlen(name) - 1]) {
  case 'f':
    extOpCode = 43;
    break; // FClamp
  // Treat all integers as unsigned
  case 'u':
  case 'i':
    extOpCode = 44;
    break; // UClamp
  default:
    return nullptr;
  }

  if (width == 1)  {
    std::vector<IdRef> extOpnds = {call->mOperand2[0], call->mOperand2[1],
                                   call->mOperand2[2]};
    return b->MakeExtInst(call->mResultType, m->getGLExt(), extOpCode,
                          extOpnds);
  }

  std::vector<IdRef> minConstituents(width, call->mOperand2[1]);
  std::unique_ptr<Instruction> min(
      b->MakeCompositeConstruct(call->mResultType, minConstituents));
  tr->insert(min.get());

  std::vector<IdRef> maxConstituents(width, call->mOperand2[2]);
  std::unique_ptr<Instruction> max(
      b->MakeCompositeConstruct(call->mResultType, maxConstituents));
  tr->insert(max.get());

  std::vector<IdRef> extOpnds = {call->mOperand2[0], min.get(), max.get()};
  return b->MakeExtInst(call->mResultType, m->getGLExt(), extOpCode,
                        extOpnds);
}


Instruction *translateExtInst(const uint32_t extOpCode,
                              const FunctionCallInst *call, Builder *b,
                              Module *m) {
  auto *ext =  b->MakeExtInst(call->mResultType, m->getGLExt(), extOpCode,
                              call->mOperand2);
  ext->setId(call->getId());
  return ext;
}

} // anonymous namespace

typedef std::function<Instruction *(const char *, const FunctionCallInst *,
                                    Transformer *, Builder *, Module *)>
    InstTrTy;

class BuiltinLookupTable {
public:
  BuiltinLookupTable() {
    for (sNameCode const *p = &mFPMathFuncOpCode[0]; p->name; p++) {
      const char *name = p->name;
      const uint32_t extOpCode = p->code;
      addMapping(name, {"*"}, {{"float+"}}, {1, 2, 3, 4},
                 [extOpCode](const char *, const FunctionCallInst *call,
                             Transformer *, Builder *b, Module *m) {
                   return translateExtInst(extOpCode, call, b, m);
                 });
    }

    addMapping("abs", {"*"}, {{"int+"}, {"char+"}}, {1, 2, 3, 4},
               [](const char *, const FunctionCallInst *call, Transformer *,
                  Builder *b, Module *m) {
                 return translateExtInst(5, call, b, m); // SAbs
               });

    addMapping("clamp", {"*"},
               {{"int+", "int", "int"}, {"float+", "float", "float"}},
               {1, 2, 3, 4},
               [](const char *name, const FunctionCallInst *call,
                  Transformer *tr, Builder *b, Module *m) {
                 return translateClamp(name, call, tr, b, m);
               });

    // To deal with ABI that treats 3-wide vectors as 4-wide
    addMapping("__rsov_clamp", {"*"},
               {{"int+", "int", "int"}, {"float+", "float", "float"}}, {3},
               [](const char *name, const FunctionCallInst *call,
                  Transformer *tr, Builder *b, Module *m) {
                 return translateClamp(name, call, tr, b, m);
               });

    addMapping("convert", {"char+", "int+", "uchar+", "uint+"},
               {{"char+"}, {"int+"}, {"uchar+"}, {"uint+"}}, {1, 2, 3, 4},
               [](const char *, const FunctionCallInst *call, Transformer *,
                  Builder *b, Module *) -> Instruction * {
                 return b->MakeUConvert(call->mResultType, call->mOperand2[0]);
               });

    addMapping("convert", {"char+", "int+", "uchar+", "uint+"}, {{"float+"}},
               {1, 2, 4},
               [](const char *, const FunctionCallInst *call, Transformer *,
                  Builder *b, Module *) -> Instruction * {
                 return b->MakeConvertFToU(call->mResultType,
                                           call->mOperand2[0]);
               });

    // To deal with ABI that treats 3-wide vectors as 4-wide
    addMapping("__rsov_convert", {"char+", "int+", "uchar+", "uint+"},
               {{"float+"}}, {3},
               [](const char *, const FunctionCallInst *call, Transformer *,
                  Builder *b, Module *) -> Instruction * {
                 return b->MakeConvertFToU(call->mResultType,
                                           call->mOperand2[0]);
               });

    addMapping("convert", {"float"}, {{"char"}, {"int"}, {"uchar"}, {"uint"}},
               {}, [](const char *, const FunctionCallInst *call, Transformer *,
                  Builder *b, Module *) {
                 return b->MakeConvertUToF(call->mResultType,
                                           call->mOperand2[0]);
               });

    addMapping("convert", {"float+"}, {{"int+"}, {"uint+"}}, {2, 4},
               [](const char *, const FunctionCallInst *call, Transformer *,
                  Builder *b, Module *) {
                 return b->MakeConvertUToF(call->mResultType,
                                           call->mOperand2[0]);
               });

    // To deal with ABI that treats 3-wide vectors as 4-wide
    addMapping("__rsov_convert", {"float+"}, {{"int+"}, {"uint+"}}, {3},
               [](const char *, const FunctionCallInst *call, Transformer *,
                  Builder *b, Module *) {
                 return b->MakeConvertUToF(call->mResultType,
                                           call->mOperand2[0]);
               });

    // To deal with ABI that treats char vectors as i32
    addMapping("__rsov_convert", {"float+"}, {{"char+"}, {"uchar+"}}, {2, 3, 4},
               [](const char *, const FunctionCallInst *call, Transformer *,
                  Builder *b, Module *) {
                 return b->MakeConvertUToF(call->mResultType,
                                           call->mOperand2[0]);
               });

    addMapping("__rsov_convert", {"uchar+", "char+"}, {{"uint+"}, {"int+"}},
               {1, 2, 3, 4},
               [](const char *, const FunctionCallInst *call, Transformer *,
                  Builder *b, Module *) {
                 return b->MakeBitcast(call->mResultType,
                                       call->mOperand2[0]);
               });

    addMapping("dot", {"*"}, {{"float+", "float+"}}, {1, 2, 4},
               [](const char *, const FunctionCallInst *call, Transformer *,
                  Builder *b, Module *) {
                 auto *dot = b->MakeDot(call->mResultType, call->mOperand2[0],
                                        call->mOperand2[1]);
                 dot->setId(call->getId());
                 return dot;
               });

    addMapping("__rsov_dot", {"*"}, {{"float+", "float+"}}, {3},
               [](const char *, const FunctionCallInst *call, Transformer *,
                  Builder *b, Module *) {
                 auto *dot = b->MakeDot(call->mResultType, call->mOperand2[0],
                                        call->mOperand2[1]);
                 dot->setId(call->getId());
                 return dot;
               });

    addMapping("mad", {"*"}, {{"float+", "float+", "float+"}}, {1, 2, 3, 4},
               [](const char *, const FunctionCallInst *call, Transformer *tr,
                  Builder *b, Module *) {
                 auto inst1 = b->MakeFMul(call->mResultType, call->mOperand2[0],
                                          call->mOperand2[1]);
                 tr->insert(inst1);
                 auto inst2 =
                     b->MakeFAdd(call->mResultType, inst1, call->mOperand2[2]);
                 inst2->setId(call->getId());
                 return inst2;
               });

    addMapping("fmin", {"*"}, {{"float+", "float+"}}, {1, 2, 3, 4},
               [](const char *, const FunctionCallInst *call, Transformer *,
                  Builder *b, Module *m) {
                 return translateExtInst(37, call, b, m); // FMin
               });

    addMapping("min", {"*"}, {{"float+", "float+"}}, {1, 2, 3, 4},
               [](const char *, const FunctionCallInst *call, Transformer *,
                  Builder *b, Module *m) {
                 return translateExtInst(37, call, b, m); // FMin
               });

    addMapping("min", {"*"}, {{"uint+", "uint+"}, {"uchar+", "uchar+"}}, {1, 2, 3, 4},
               [](const char *, const FunctionCallInst *call, Transformer *,
                  Builder *b, Module *m) {
                 return translateExtInst(38, call, b, m); // UMin
               });

    addMapping("min", {"*"}, {{"int+", "int+"}, {"char+", "char+"}}, {1, 2, 3, 4},
               [](const char *, const FunctionCallInst *call, Transformer *,
                  Builder *b, Module *m) {
                 return translateExtInst(39, call, b, m); // SMin
               });

    addMapping("max", {"*"}, {{"float+", "float+"}}, {1, 2, 3, 4},
               [](const char *, const FunctionCallInst *call, Transformer *,
                  Builder *b, Module *m) {
                 return translateExtInst(40, call, b, m); // FMax
               });

    addMapping("fmax", {"*"}, {{"float+", "float+"}}, {1, 2, 3, 4},
               [](const char *, const FunctionCallInst *call, Transformer *,
                  Builder *b, Module *m) {
                 return translateExtInst(40, call, b, m); // FMax
               });

    addMapping("max", {"*"}, {{"uint+", "uint+"}, {"uchar+", "uchar+"}}, {1, 2, 3, 4},
               [](const char *, const FunctionCallInst *call, Transformer *,
                  Builder *b, Module *m) {
                 return translateExtInst(41, call, b, m); // UMax
               });

    addMapping("max", {"*"}, {{"int+", "int+"}, {"char+", "char+"}}, {1, 2, 3, 4},
               [](const char *, const FunctionCallInst *call, Transformer *,
                  Builder *b, Module *m) {
                 return translateExtInst(42, call, b, m); // SMax
               });

    addMapping("mix", {"*"}, {{"float+", "float+", "float"}}, {1, 2, 3, 4},
               [](const char *, const FunctionCallInst *call, Transformer *tr,
                  Builder *b, Module *m) {
                 auto *start = call->mOperand2[0].mInstruction;
                 auto *stop = call->mOperand2[1].mInstruction;
                 auto *frac = call->mOperand2[2].mInstruction;
                 auto *result_type = call->mResultType.mInstruction;
                 auto *diff = b->MakeFSub(result_type, stop, start);
                 tr->insert(diff);
                 auto *scaled = b->MakeFMul(result_type, diff, frac);
                 tr->insert(scaled);
                 auto *result = b->MakeFAdd(result_type, start, scaled);
                 result->setId(call->getId());
                 return result;
               });

    addMapping("powr", {"*"}, {{"float+", "float+"}}, {1, 2, 3, 4},
               [](const char *, const FunctionCallInst *call, Transformer *,
                  Builder *b, Module *m) {
                 return translateExtInst(26, call, b, m);
               });

    addMapping("native_powr", {"*"}, {{"float+", "float+"}}, {1, 2, 3, 4},
               [](const char *, const FunctionCallInst *call, Transformer *,
                  Builder *b, Module *m) {
                 return translateExtInst(26, call, b, m);
               });

    addMapping("rsAllocationGetDimX", {"*"}, {{"rsov_allocation"}}, {1},
               [](const char *, const FunctionCallInst *call, Transformer *tr,
                  Builder *b, Module *) {
                 auto Buffer = static_cast<VariableInst*>(call->mOperand2[0].mInstruction);
                 auto *inst = generateDimensionComputation(Buffer, 0, tr, b);
                 inst->setId(call->getId());
                 return inst;
               });

    addMapping("rsAllocationGetDimY", {"*"}, {{"rsov_allocation"}}, {1},
               [](const char *, const FunctionCallInst *call, Transformer *tr,
                  Builder *b, Module *) {
                 auto Buffer = static_cast<VariableInst*>(call->mOperand2[0].mInstruction);
                 auto *inst = generateDimensionComputation(Buffer, 1, tr, b);
                 inst->setId(call->getId());
                 return inst;
               });

    addMapping("rsAllocationGetDimZ", {"*"}, {{"rsov_allocation"}}, {1},
               [](const char *, const FunctionCallInst *call, Transformer *tr,
                  Builder *b, Module *) {
                 auto Buffer = static_cast<VariableInst*>(call->mOperand2[0].mInstruction);
                 auto *inst = generateDimensionComputation(Buffer, 2, tr, b);
                 inst->setId(call->getId());
                 return inst;
               });

    // TODO: add other dimensions for rsAllocationGetDim* than X, Y, Z.

    addMapping("rsGetElementAt",
               // Return types
               {"char+", "short+", "int+", "long+",
                   "uchar+", "ushort+", "uint+", "ulong+",
                   "float+", "double+"},
               // Arguments
               {{"rsov_allocation", "uint"},
                   {"rsov_allocation", "uint", "uint"},
                     {"rsov_allocation", "uint", "uint", "uint"}},
               {1, 2, 3, 4},
               [](const char *name, const FunctionCallInst *call, Transformer *tr,
                  Builder *b, Module *m) {
                 std::cout << "translating: "<<name << std::endl;

                 auto arg_it = call->mOperand2.begin();
                 const char *var_name = m->lookupNameByInstruction(arg_it->mInstruction);
                 const auto &arg_end = call->mOperand2.end();
                 auto Buffer =
                   reinterpret_cast<VariableInst *>(arg_it->mInstruction);
                 arg_it++;

                 const auto &C = rs2spirv::Context::getInstance();

                 if (C.getFlagUsingImages()) {
                   static const char *suffix = ".$ro.$rsov";
                   std::string proper_name(var_name, strlen(var_name) - strlen(suffix));
                   const uint32_t slot = C.getSlotForExportVar(proper_name.c_str());
                   if (C.getReadOnlyGlobalAllocFlags()[slot]) {
                     // Use OpImageFetch for read-only global Allocations
                     GlobalSection *gs = tr->getGlobalSection();
                     auto *ResTy = static_cast<TypeVectorInst *>(call->mResultType.mInstruction);
                     auto *ComponentType = ResTy->mOperand1.mInstruction;
                     auto *ImageType = gs->getImageType(ComponentType,
                                                        Dim::Dim3D,
                                                        0,  // Non-depth image
                                                        0,  // Non-arrayed
                                                        0,  // Single-sampled
                                                        1,  // Sampled
                                                        ImageFormat::Unknown,
                                                        nullptr  /*qualifier*/);
                     auto *SampledImageType = gs->getSampledImageType(ImageType);
                     // In this case, "Buffer" is actually a sampled image.
                     auto *load = b->MakeLoad(SampledImageType, Buffer);
                     tr->insert(load);
                     auto *img = b->MakeImage(ImageType, load);
                     tr->insert(img);
                     auto *coord = generateCoordinateVector(arg_it, arg_end, tr, b);
                     auto *fetch = b->MakeImageFetch(ResTy, img, coord);
                     fetch->setId(call->getId());
                     return static_cast<Instruction*>(fetch);
                   }
                 }

                 auto Index = generateIndexComputation(Buffer, arg_it, arg_end, tr, b);
                 AccessChainInst *ElemPtr = generateElementPointer(Buffer, Index, tr, b);
                 auto ElemPtrTy = ElemPtr->mResultType.mInstruction;

                 LoadInst *inst = b->MakeLoad(ElemPtrTy, ElemPtr);
                 inst->setId(call->getId());

                 return static_cast<Instruction*>(inst);
               });

    for (auto elem_type : {"char+", "short+", "int+", "long+",
          "uchar+", "ushort+", "uint+", "ulong+",
          "float+", "double+"}) {
      addMapping("rsSetElementAt",
                 // This is not really the return type, but a suffix to the
                 // function name, indicating the type of the element.
                 {elem_type},
                 {{"rsov_allocation", elem_type, "uint"},
                     {"rsov_allocation", elem_type, "uint", "uint"},
                       {"rsov_allocation", elem_type, "uint", "uint", "uint"}},
                 {1, 2, 3, 4},
                 [](const char *name, const FunctionCallInst *call, Transformer *tr,
                    Builder *b, Module *) {
                   std::cout << "translating: "<<name << std::endl;

                   auto arg_it = call->mOperand2.begin();
                   const auto &arg_end = call->mOperand2.end();
                   auto Buffer =
                     reinterpret_cast<VariableInst *>(arg_it->mInstruction);
                   arg_it++;  // move to the second argument
                   arg_it++;  // move to the third argument
                   auto Index = generateIndexComputation(Buffer, arg_it, arg_end, tr, b);
                   AccessChainInst *ElemPtr = generateElementPointer(Buffer, Index, tr, b);

                   auto Value = call->mOperand2[1].mInstruction;

                   StoreInst *inst = b->MakeStore(ElemPtr, Value);
                   inst->setId(call->getId());

                   return inst;
                 });
    }

    addMapping("__rsov_rsUnpackColor8888", {"*"}, {{"uchar+"}}, {4},
               [](const char *, const FunctionCallInst *call, Transformer *tr,
                  Builder *b, Module *m) {
                 auto *cast = b->MakeBitcast(m->getUnsignedIntType(32),
                                            call->mOperand2[0]);
                 tr->insert(cast);
                 auto *unpack = b->MakeExtInst(call->mResultType, m->getGLExt(), 64,
                                               {cast}); // UnpackUnorm4x8
                 unpack->setId(call->getId());
                 return unpack;
               });

    addMapping("__rsov_rsPackColorTo8888", {"*"}, {{"float+"}}, {3, 4},
               [](const char *, const FunctionCallInst *call, Transformer *tr,
                  Builder *b, Module *m) {
                 // PackUnorm4x8
                 auto *packed = b->MakeExtInst(call->mResultType, m->getGLExt(),
                                               55, {call->mOperand2[0]});
                 tr->insert(packed);
                 auto *cast = b->MakeBitcast(
                     tr->getGlobalSection()->getVectorType(m->getUnsignedIntType(8), 4), packed);
                 cast->setId(call->getId());
                 return cast;
               });
  }

  static const BuiltinLookupTable &getInstance() {
    static BuiltinLookupTable table;
    return table;
  }

  void addMapping(const char *funcName,
                  const std::vector<std::string> &retTypes,
                  const std::vector<std::vector<std::string>> &argTypes,
                  const std::vector<uint8_t> &vecWidths, InstTrTy fp) {
    for (auto width : vecWidths) {
      for (auto retType : retTypes) {
        std::string suffixed(funcName);
        if (retType != "*") {
          if (retType.back() == '+') {
            retType.pop_back();
            if (width > 1) {
              retType.append(1, '0' + width);
            }
          }
          suffixed.append("_").append(retType);
        }

        for (auto argList : argTypes) {
          std::string args("(");
          bool first = true;
          for (auto argType : argList) {
            if (first) {
              first = false;
            } else {
              args.append(", ");
            }
            if (argType.front() == 'u') {
              argType.replace(0, 1, "unsigned ");
            }
            if (argType.back() == '+') {
              argType.pop_back();
              if (width > 1) {
                argType.append(" vector[");
                argType.append(1, '0' + width);
                argType.append("]");
              }
            }
            args.append(argType);
          }
          args.append(")");
          mFuncNameMap[suffixed + args] = fp;
        }
      }
    }
  }

  InstTrTy lookupTranslation(const char *mangled) const {
    const char *demangled =
        __cxxabiv1::__cxa_demangle(mangled, nullptr, nullptr, nullptr);

    if (!demangled) {
      // All RS runtime/builtin functions are overloaded, therefore
      // name-mangled.
      return nullptr;
    }

    std::string strDemangled(demangled);

    auto it = mFuncNameMap.find(strDemangled);
    if (it == mFuncNameMap.end()) {
      return nullptr;
    }
    return it->second;
  }

private:
  static Instruction *generateDimensionComputation(
      VariableInst *Buffer,
      uint32_t dim,
      Transformer *tr,
      Builder *b) {
    GlobalSection *gs = tr->getGlobalSection();
    TypeIntInst *UInt32Ty = gs->getIntType(32, false);
    auto UInt32PtrType = gs->getPointerType(StorageClass::Uniform, UInt32Ty);
    ConstantInst *Offset = gs->getConstant(UInt32Ty, dim + 1);
    AccessChainInst *LoadPtr =
      b->MakeAccessChain(UInt32PtrType, Buffer, {Offset});
    tr->insert(LoadPtr);

    return b->MakeLoad(UInt32Ty, LoadPtr);
  }

  static Instruction *getElementType(TypeStructInst *AllocationType) {
    TypeRuntimeArrayInst *ArrayTy = static_cast<TypeRuntimeArrayInst *>(
        AllocationType->mOperand1[8].mInstruction);
    return ArrayTy->mOperand1.mInstruction;
  }

  static Instruction *generateCoordinateVector(
      std::vector<IdRef>::const_iterator CoordIter,
      const std::vector<IdRef>::const_iterator &CoordEnd,
      Transformer *tr, Builder *b) {
    GlobalSection *gs = tr->getGlobalSection();

    Instruction *CoordX = (CoordIter++)->mInstruction;

    if (CoordIter == CoordEnd) {
      return CoordX;
    }

    Instruction *CoordY = (CoordIter++)->mInstruction;

    TypeIntInst *UIntTy = gs->getIntType(32, false);

    if (CoordIter == CoordEnd) {
      auto V2UIntTy = gs->getVectorType(UIntTy, 2);
      auto XY = b->MakeCompositeConstruct(V2UIntTy);
      XY->mOperand1 = {CoordX, CoordY};
      tr->insert(XY);
      return XY;
    }

    Instruction *CoordZ = (CoordIter++)->mInstruction;

    auto V3UIntTy = gs->getVectorType(UIntTy, 3);
    auto XYZ = b->MakeCompositeConstruct(V3UIntTy);
    XYZ->mOperand1 = {CoordX, CoordY, CoordZ};
    tr->insert(XYZ);

    return XYZ;
  }

  // call is a rsGetElementAt_*() or rsSetElementAt_*() call.
  static Instruction *generateIndexComputation(
      VariableInst *Buffer,
      std::vector<IdRef>::const_iterator CoordIter,
      const std::vector<IdRef>::const_iterator &CoordEnd,
      Transformer *tr,
      Builder *b) {
    GlobalSection *gs = tr->getGlobalSection();
    TypeIntInst *UIntTy = gs->getIntType(32, false);
    Instruction *CoordX = (CoordIter++)->mInstruction;
    Instruction *Index = CoordX;
    if (CoordIter != CoordEnd) {
      Instruction *CoordY = (CoordIter++)->mInstruction;
      Instruction *Width = generateDimensionComputation(Buffer, 0, tr, b);
      tr->insert(Width);
      Instruction *YShift = CoordY;
      if (CoordIter != CoordEnd) {
        Instruction *CoordZ = (CoordIter++)->mInstruction;
        Instruction *Height = generateDimensionComputation(Buffer, 1, tr, b);
        tr->insert(Height);
        Instruction *ZShift = b->MakeIMul(UIntTy, CoordZ, Height);
        tr->insert(ZShift);
        YShift = b->MakeIAdd(UIntTy, YShift, ZShift);
        tr->insert(YShift);
      }
      Instruction *YZShift = b->MakeIMul(UIntTy, YShift, Width);
      tr->insert(YZShift);
      Index = b->MakeIAdd(UIntTy, Index, YZShift);
      tr->insert(Index);
    }
    return Index;
  }

  static AccessChainInst *generateElementPointer(
      VariableInst *Buffer,
      Instruction *Index,
      Transformer *tr,
      Builder *b) {
    GlobalSection *gs = tr->getGlobalSection();
    auto AllocPtrTy =
      static_cast<TypePointerInst *>(Buffer->mResultType.mInstruction);
    auto AllocTy =
      static_cast<TypeStructInst *>(AllocPtrTy->mOperand2.mInstruction);
    auto ElemTy = getElementType(AllocTy);
    auto ElemPtrTy = gs->getPointerType(StorageClass::Function, ElemTy);
    auto UIntTy = gs->getIntType(32, false);
    ConstantInst *ConstEight = gs->getConstant(UIntTy, 8);
    auto ElemPtr =
      b->MakeAccessChain(ElemPtrTy, Buffer, {ConstEight, Index});
    tr->insert(ElemPtr);
    return ElemPtr;
  }

  struct sNameCode {
    const char *name;
    uint32_t code;
  };

  static sNameCode constexpr mFPMathFuncOpCode[] = {
      {"abs", 4},         {"floor", 8},      {"sin", 13},       {"cos", 14},   {"tan", 15},
      {"asin", 16},       {"acos", 17},      {"atan", 18},  {"sinh", 19},
      {"cosh", 20},       {"tanh", 21},      {"asinh", 22}, {"acosh", 23},
      {"atanh", 24},      {"atan2", 25},//     {"powr", 26},  {"native_powr", 26},
      {"exp", 27},        {"native_exp", 27}, {"log", 28},  {"exp2", 29},
      {"log2", 30},       {"sqrt", 31},      {"modf", 35},  {"min", 37},
      {"max", 40},        {"length", 66},    {"normalize", 69}, {nullptr, 0},
  };

  std::map<std::string, InstTrTy> mFuncNameMap;

}; // BuiltinLookupTable

BuiltinLookupTable::sNameCode constexpr BuiltinLookupTable::mFPMathFuncOpCode[];

class BuiltinTransformer : public Transformer {
public:
  // BEGIN: cleanup unrelated to builtin functions, but necessary for LLVM-SPIRV
  // converter generated code.

  // TODO: Move these in its own pass

  std::vector<uint32_t> runAndSerialize(Module *module, int *error) override {
    module->addExtInstImport("GLSL.std.450");
    return Transformer::runAndSerialize(module, error);
  }

  Instruction *transform(CapabilityInst *inst) override {
    // Remove capabilities Address, Linkage, and Kernel.
    if (inst->mOperand1 == Capability::Addresses ||
        inst->mOperand1 == Capability::Linkage ||
        inst->mOperand1 == Capability::Kernel) {
      return nullptr;
    }
    return inst;
  }

  Instruction *transform(ExtInstImportInst *inst) override {
    if (inst->mOperand1.compare("OpenCL.std") == 0) {
      return nullptr;
    }
    return inst;
  }

  // Treat all integers as unsigned in the generated SPIR-V. Therefore, all
  // conversion to integers should be to unsigned integers.
  Instruction *transform(ConvertFToSInst *inst) override {
    auto newInst = mBuilder.MakeConvertFToU(inst->mResultType, inst->mOperand1);
    newInst->setId(inst->getId());
    return newInst;
  }

  // Qualcomm Vulkan driver has problem handling Undef. Transform them to zeros.
  Instruction *transform(UndefInst *inst) override {
    Instruction *newInst;
    Instruction *resTy = inst->mResultType.mInstruction;
    LiteralContextDependentNumber litZero = {0};

    if (resTy->getOpCode() != OpTypeVector) {
      // Replace a scalar type Undef with an OpConstant
      // TODO: instead of making a zero, get one from the module.
      newInst = mBuilder.MakeConstant(resTy, litZero);
    } else {
      // Replace a vector type Undef with an OpConstantComposite
      TypeVectorInst *vecTy = static_cast<TypeVectorInst *>(resTy);
      Instruction *compTy = vecTy->mOperand1.mInstruction;
      // TODO: instead of making a zero, get one from the module.
      auto zero = mBuilder.MakeConstant(compTy, litZero);
      insert(zero);

      const int width = vecTy->mOperand2;
      auto constComp = mBuilder.MakeConstantComposite(inst->mResultType);
      for (int i = 0; i < width; i++) {
        constComp->mOperand1.push_back(zero);
      }
      newInst = constComp;
    }
    newInst->setId(inst->getId());
    return newInst;
  }

  Instruction *transform(InBoundsPtrAccessChainInst *inst) override {
    // Transform any OpInBoundsPtrAccessChain instruction to an
    // OpInBoundsAccessChain instruction, since the former is not allowed by
    // the Vulkan validation rules.
    auto newInst = mBuilder.MakeInBoundsAccessChain(
        inst->mResultType, inst->mOperand1, inst->mOperand3);
    newInst->setId(inst->getId());
    return newInst;
  }

  Instruction *transform(SourceInst *inst) override {
    if (inst->mOperand1 == SourceLanguage::Unknown) {
      return nullptr;
    }
    return inst;
  }

  Instruction *transform(DecorateInst *inst) override {
    if (inst->mOperand2 == Decoration::LinkageAttributes ||
        inst->mOperand2 == Decoration::Alignment) {
      return nullptr;
    }
    return inst;
  }

  Instruction *transform(VectorShuffleInst *inst) override {
    const auto &E = inst->mOperand3.end();
    for (auto it = inst->mOperand3.begin(); it != E; it++) {
      if (*it == -1) {
        *it = 0;
      }
    }
    return inst;
  }

  // END: cleanup unrelated to builtin functions

  Instruction *transform(FunctionCallInst *call) {
    FunctionInst *func =
        static_cast<FunctionInst *>(call->mOperand1.mInstruction);
    // TODO: attach name to the instruction to avoid linear search in the debug
    // section, i.e.,
    // const char *name = func->getName();
    const char *name = getModule()->lookupNameByInstruction(func);
    if (!name) {
      return call;
    }

    // Maps name into a SPIR-V instruction
    auto fpTranslate =
        BuiltinLookupTable::getInstance().lookupTranslation(name);
    if (!fpTranslate) {
      std::cerr << "failed mapping function call " << name << "\n";
      return call;
    }
    Instruction *inst = fpTranslate(name, call, this, &mBuilder, getModule());

    if (inst) {
      std::cerr << "changing new instruction " << inst->getId()
                << " to existing id ";
      inst->setId(call->getId());
      std::cerr << inst->getId() << '\n';
    }

    return inst;
  }

private:
  Builder mBuilder;
};

} // namespace spirit
} // namespace android

namespace rs2spirv {

android::spirit::Pass *CreateBuiltinPass() {
  return new android::spirit::BuiltinTransformer();
}

} // namespace rs2spirv
