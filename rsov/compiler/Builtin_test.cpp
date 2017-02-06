#include "Builtin.h"

#include "file_utils.h"
#include "gtest/gtest.h"
#include "spirit.h"

namespace android {
namespace spirit {

TEST(BuiltinTest, testBuiltinTranslation) {
  auto words = readFile<uint32_t>("spirit/test_data/greyscale.spv");
  std::unique_ptr<InputWordStream> IS(new DequeWordStream(std::move(words)));
  std::unique_ptr<Module> m(android::spirit::Deserialize<Module>(*IS));

  ASSERT_NE(nullptr, m);

  Builder b;
  m->setBuilder(&b);

  int error;
  auto words1 = rs2spirv::TranslateBuiltins(b, m.get(), &error);

  ASSERT_EQ(0, error);

  std::unique_ptr<InputWordStream> IS1(new DequeWordStream(std::move(words1)));
  std::unique_ptr<Module> m1(android::spirit::Deserialize<Module>(*IS1));

  ASSERT_NE(nullptr, m1);
}

} // spirit
} // android

