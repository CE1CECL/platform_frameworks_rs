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

#include "pass_queue.h"

#include "file_utils.h"
#include "inline.h"
#include "spirit.h"
#include "test_utils.h"
#include "transformer.h"
#include "gtest/gtest.h"

#include <stdint.h>

namespace android {
namespace spirit {

class InlinePassTest : public ::testing::Test {
protected:
  virtual void SetUp() { mWords = readWords("convolve3x3.spv"); }

  std::vector<uint32_t> mWords;

private:
  std::vector<uint32_t> readWords(const char *testFile) {
    static const std::string testDataPath(
        "frameworks/rs/rsov/compiler/spirit/test_data/");
    const std::string &fullPath = getAbsolutePath(testDataPath + testFile);
    return readFile<uint32_t>(fullPath);
  }
};

TEST_F(InlinePassTest, test1) {
  //std::unique_ptr<Module> m(Deserialize<Module>(mWords));
  Module *m = Deserialize<Module>(mWords);

  ASSERT_NE(nullptr, m);

  ASSERT_TRUE(m->resolveIds());

#if 0
  EXPECT_EQ(8, countEntity<FunctionInst>(m.get()));
  EXPECT_EQ(1, countEntity<FunctionCallInst>(m.get()));
#else
  EXPECT_EQ(8, countEntity<FunctionInst>(m));
  EXPECT_EQ(1, countEntity<FunctionCallInst>(m));
#endif

  // TODO: don't need a queue. just directly apply the pass
  PassQueue passes;
  passes.append(CreateSpiritInlinePass());
  //auto m1 = passes.run(m.get());
  auto m1 = passes.run(m);

  ASSERT_NE(nullptr, m1);

  ASSERT_TRUE(m1->resolveIds());

  EXPECT_EQ(8, countEntity<FunctionInst>(m1));
  EXPECT_EQ(0, countEntity<FunctionCallInst>(m1));

  //delete m1;
  delete m;
}

} // namespace spirit
} // namespace android
