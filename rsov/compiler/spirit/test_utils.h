#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#include "gtest/gtest.h"

namespace android {
namespace spirit {

template <typename T> class EntityCounter : public DoNothingVisitor {
public:
  EntityCounter() : mCount(0) {}

  void visit(T *) override { mCount++; }

  int getCount() const { return mCount; }

private:
  int mCount;
};

template <typename T> int countEntity(Entity* e) {
  EntityCounter<T> v;
  e->accept(&v);
  return v.getCount();
}

// Returns a caller owned string for the full path to the relative path inside
// the Android source tree
static inline std::string getAbsolutePath(const std::string &relativePath) {
  std::string full(getenv("ANDROID_BUILD_TOP"));
  return full.append("/").append(relativePath);
}

} // namespace spirit
} // namespace android

#endif // TEST_UTILS_H
