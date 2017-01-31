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

#include <fstream>
#include <memory>

#include "deque_word_stream.h"
#include "file_utils.h"
#include "gtest/gtest.h"
#include "instructions.h"
#include "module.h"
#include "test_utils.h"

namespace android {
namespace spirit {

TEST(ModuleTest, testDeserialization1) {
  auto words = readFile<uint32_t>("test_data/greyscale.spv");
  std::unique_ptr<InputWordStream> IS(new DequeWordStream(std::move(words)));
  Module *m = Deserialize<Module>(*IS);

  ASSERT_NE(nullptr, m);

  int count = 0;
  std::unique_ptr<IVisitor> v(
      CreateInstructionVisitor([&count](Instruction *) -> void {
          count++;
      }));
  v->visit(m);

  ASSERT_EQ(count, 123);

  // TODO:: checkCount<Instruction>() does not work correctly
  //  EXPECT_TRUE(checkCount<Instruction>(m, 123));
  checkCount<AccessChainInst>(m, 5);
  checkCount<BitcastInst>(m, 2);
  checkCount<CapabilityInst>(m, 1);
  checkCount<CompositeConstructInst>(m, 1);
  checkCount<ConstantInst>(m, 5);
  checkCount<ConstantCompositeInst>(m, 1);
  checkCount<DecorateInst>(m, 11);
  checkCount<DotInst>(m, 1);
  checkCount<EntryPointInst>(m, 1);
  checkCount<ExecutionModeInst>(m, 1);
  checkCount<ExtInstImportInst>(m, 1);
  checkCount<FunctionInst>(m, 2);
  checkCount<FunctionCallInst>(m, 1);
  checkCount<FunctionEndInst>(m, 2);
  checkCount<FunctionParameterInst>(m, 1);
  checkCount<IAddInst>(m, 1);
  checkCount<IMulInst>(m, 1);
  checkCount<ImageInst>(m, 1);
  checkCount<ImageFetchInst>(m, 1);
  checkCount<LabelInst>(m, 2);
  checkCount<LoadInst>(m, 11);
  checkCount<MemberDecorateInst>(m, 4);
  checkCount<MemberNameInst>(m, 4);
  checkCount<MemoryModelInst>(m, 1);
  checkCount<NameInst>(m, 14);
  checkCount<ReturnInst>(m, 1);
  checkCount<ReturnValueInst>(m, 1);
  checkCount<SourceInst>(m, 1);
  checkCount<SourceExtensionInst>(m, 3);
  checkCount<StoreInst>(m, 6);
  checkCount<TypeFloatInst>(m, 1);
  checkCount<TypeFunctionInst>(m, 2);
  checkCount<TypeImageInst>(m, 1);
  checkCount<TypeIntInst>(m, 2);
  checkCount<TypePointerInst>(m, 10);
  checkCount<TypeRuntimeArrayInst>(m, 1);
  checkCount<TypeSampledImageInst>(m, 1);
  checkCount<TypeStructInst>(m, 2);
  checkCount<TypeVectorInst>(m, 4);
  checkCount<TypeVoidInst>(m, 1);
  checkCount<VariableInst>(m, 9);
  checkCount<VectorShuffleInst>(m, 1);
  checkCount<EntryPointDefinition>(m, 1);
  checkCount<DebugInfoSection>(m, 1);
  checkCount<GlobalSection>(m, 1);
  checkCount<FunctionDefinition>(m, 2);
}

TEST(ModuleTest, testDeserialization2) {
  auto words = readFile<uint32_t>("test_data/invert.spv");
  std::unique_ptr<InputWordStream> IS(new DequeWordStream(words));
  Module *m = Deserialize<Module>(*IS);

  ASSERT_NE(nullptr, m);

  std::unique_ptr<DequeWordStream> S(new DequeWordStream());
  m->Serialize(*S);
  std::vector<uint32_t> outwords(S->begin(), S->end());

  // writeFile<uint32_t>("build/greyscale.spv", outwords);

  EXPECT_TRUE(words == outwords);
}

TEST(ModuleTest, testSerialization1) {
  auto words = readFile<uint32_t>("test_data/greyscale.spv");
  std::unique_ptr<InputWordStream> IS(new DequeWordStream(words));
  Module *m = Deserialize<Module>(*IS);

  ASSERT_NE(nullptr, m);
  checkCount<FunctionDefinition>(m, 2);

  std::unique_ptr<DequeWordStream> S(new DequeWordStream());
  m->Serialize(*S);
  std::vector<uint32_t> outwords(S->begin(), S->end());

  // writeFile<uint32_t>("build/greyscale.spv", outwords);

  EXPECT_TRUE(words == outwords);
}

TEST(ModuleTest, testSerialization2) {
  auto words = readFile<uint32_t>("test_data/greyscale2.spv");
  std::unique_ptr<InputWordStream> IS(new DequeWordStream(words));
  Module *m = Deserialize<Module>(*IS);

  ASSERT_NE(nullptr, m);
  checkCount<FunctionDefinition>(m, 1);

  std::unique_ptr<DequeWordStream> S(new DequeWordStream());
  m->Serialize(*S);

  std::vector<uint32_t> outwords(S->begin(), S->end());

  // writeFile<uint32_t>("build/greyscale2.spv", outwords);

  EXPECT_TRUE(words == outwords);
}

TEST(ModuleTest, testLookupByName) {
  auto words = readFile<uint32_t>("test_data/greyscale.spv");
  std::unique_ptr<InputWordStream> IS(new DequeWordStream(words));
  Module *m = Deserialize<Module>(*IS);

  ASSERT_NE(nullptr, m);

  m->resolveIds();

  Instruction *mainFunc = m->lookupByName("main");

  EXPECT_NE(nullptr, mainFunc);
  EXPECT_STREQ("main", m->lookupNameByInstruction(mainFunc));

  auto i = static_cast<FunctionInst*>(m->lookupByName("greyscale(vf4;"));
  ASSERT_NE(nullptr, i);

  auto kernel = m->getFunctionDefinitionFromInstruction(i);
  ASSERT_NE(nullptr, kernel);

  auto pt = static_cast<FunctionInst*>(m->lookupByName("greyscale(vf4;"));
  EXPECT_NE(nullptr, kernel->getParameter(0));
  EXPECT_NE(nullptr, kernel->getReturnType());

  EXPECT_NE(nullptr, m->lookupFunctionDefinitionByName("greyscale(vf4;"));
}

TEST(ModuleTest, testGetSize) {
  std::unique_ptr<Module> m (new Module());
  EXPECT_EQ(4UL, m->getSize(m->getIntType(32)));
  EXPECT_EQ(4UL, m->getSize(m->getIntType(32,0)));
  EXPECT_EQ(4UL, m->getSize(m->getFloatType(32)));
  EXPECT_EQ(16UL, m->getSize(m->getVectorType(m->getFloatType(32), 4)));
}

} // namespace spirit
} // namespace android
