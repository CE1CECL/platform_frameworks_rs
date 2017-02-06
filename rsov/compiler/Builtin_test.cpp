#include "Builtin.h"

#include "file_utils.h"
#include "gtest/gtest.h"
#include "spirit.h"
#include "test_utils.h"

namespace android {
namespace spirit {

TEST(BuiltinTest, testBuiltinTranslation) {
  const std::string testFile("greyscale.spv");
  const std::string testDataPath("frameworks/rs/rsov/compiler/spirit/test_data/");
  const std::string &fullPath = getAbsolutePath(testDataPath + testFile);
  auto words =  readFile<uint32_t>(fullPath);
  std::unique_ptr<InputWordStream> IS(InputWordStream::Create(std::move(words)));
  std::unique_ptr<Module> m(Deserialize<Module>(*IS));

  ASSERT_NE(nullptr, m);

  Builder b;
  m->setBuilder(&b);

  int error;
  auto words1 = rs2spirv::TranslateBuiltins(b, m.get(), &error);

  ASSERT_EQ(0, error);

  std::unique_ptr<InputWordStream> IS1(InputWordStream::Create(std::move(words1)));
  std::unique_ptr<Module> m1(Deserialize<Module>(*IS1));

  ASSERT_NE(nullptr, m1);
}

} // spirit
} // android

