#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#include "gtest/gtest.h"

template <typename T> class EntityCounter : public DoNothingVisitor {
public:
  EntityCounter() : mCount(0) {}

  void visit(T *) override { mCount++; }

  int getCount() const { return mCount; }

private:
  int mCount;
};

template <typename T> void checkCount(Entity *e, int expected) {
  EntityCounter<T> v;
  e->accept(&v);

  EXPECT_EQ(expected, v.getCount());
}

#endif // TEST_UTILS_H
