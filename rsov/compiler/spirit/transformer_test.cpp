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

#include "transformer.h"

#include <stdint.h>

#include "file_utils.h"
#include "gtest/gtest.h"
#include "spirit.h"
#include "test_utils.h"

namespace android {
namespace spirit {

namespace {

class MulToAddTransformer : public Transformer {
public:
  Instruction *transform(IMulInst *mul) override {
    auto ret = new IAddInst(mul->mResultType, mul->mOperand1, mul->mOperand2);
    ret->setId(mul->getId());
    return ret;
  }
};

class Deleter : public Transformer {
public:
  Instruction *transform(IMulInst *) override {
    return nullptr;
  }
};

} // annonymous namespace

TEST(TransformerTest, testMulToAdd) {
  DequeWordStream IS(readFile<uint32_t>("test_data/greyscale.spv"));
  std::unique_ptr<Module> m(Deserialize<Module>(IS));

  ASSERT_NE(nullptr, m.get());

  checkCount<IAddInst>(m.get(), 1);
  checkCount<IMulInst>(m.get(), 1);

  MulToAddTransformer trans;
  std::unique_ptr<Module> m1(trans.applyTo(m.get()));

  ASSERT_NE(nullptr, m1.get());

  ASSERT_TRUE(m1->resolveIds());

  checkCount<IAddInst>(m1.get(), 2);
  checkCount<IMulInst>(m1.get(), 0);
}

TEST(TransformerTest, testDeletion) {
  DequeWordStream IS(readFile<uint32_t>("test_data/greyscale.spv"));
  std::unique_ptr<Module> m(Deserialize<Module>(IS));

  ASSERT_NE(nullptr, m.get());

  checkCount<IMulInst>(m.get(), 1);

  Deleter trans;
  std::unique_ptr<Module> m1 (trans.applyTo(m.get()));

  ASSERT_NE(nullptr, m1.get());

  // ASSERT_TRUE(m1->resolveIds());

  checkCount<IAddInst>(m1.get(), 1);
  checkCount<IMulInst>(m1.get(), 0);
}

} // namespace spirit
} // namespace android
