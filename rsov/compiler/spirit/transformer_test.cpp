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
