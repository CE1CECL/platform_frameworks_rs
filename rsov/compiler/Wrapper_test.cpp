#include "Wrapper.h"
#include "bcinfo/MetadataExtractor.h"
#include "file_utils.h"
#include "gtest/gtest.h"
#include "spirit.h"
#include "test_utils.h"

namespace android {
namespace spirit {

TEST(WrapperTest, testAddBuffer) {
  Builder b;
  Module m(&b);
  auto elemType  = m.getIntType(32);
  VariableInst *buffer = AddBuffer(elemType, 2, b, &m);
  ASSERT_NE(nullptr, buffer);

  GlobalSection *gs = m.getGlobalSection();

  checkCount<TypeRuntimeArrayInst>(gs, 1);
  checkCount<TypeStructInst>(gs, 1);
  checkCount<VariableInst>(gs, 1);
}

TEST(WrapperTest, testAddWrapper1) {
  DequeWordStream IS(readFile<uint32_t>("spirit/test_data/greyscale.spv"));
  std::unique_ptr<Module> m(Deserialize<Module>(IS));

  ASSERT_NE(nullptr, m);

  Builder b;
  m->setBuilder(&b);

  uint32_t sig = bcinfo::MD_SIG_Kernel | bcinfo::MD_SIG_In | bcinfo::MD_SIG_Out;

  bool success = AddWrapper("foo", sig, 1, b, m.get());
  EXPECT_FALSE(success);

  success = AddWrapper("greyscale(vf4;", sig, 1, b, m.get());
  EXPECT_TRUE(success); 

  // The input already has an entry point
  checkCount<EntryPointDefinition>(m.get(), 2);
}

TEST(WrapperTest, testAddWrapper2) {
  DequeWordStream IS(readFile<uint32_t>("spirit/test_data/invert.spv"));
  std::unique_ptr<Module> m(Deserialize<Module>(IS));

  ASSERT_NE(nullptr, m);

  Builder b;
  m->setBuilder(&b);

  uint32_t sig = bcinfo::MD_SIG_Kernel | bcinfo::MD_SIG_In | bcinfo::MD_SIG_Out;

  bool success = AddWrapper("foo", sig, 1, b, m.get());
  EXPECT_FALSE(success);

  success = AddWrapper("invert", sig, 1, b, m.get());
  ASSERT_TRUE(success);

  checkCount<EntryPointDefinition>(m.get(), 1);
}

TEST(WrapperTest, testAddWrapperForRoot) {
  DequeWordStream IS(readFile<uint32_t>("spirit/test_data/invert.spv"));
  std::unique_ptr<Module> m(Deserialize<Module>(IS));

  ASSERT_NE(nullptr, m);

  Builder b;
  m->setBuilder(&b);

  bool success = AddWrapper("root", 0, 1, b, m.get());
  ASSERT_TRUE(success);
}

} // namespace spirit
} // namespace android
