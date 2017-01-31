#ifndef STL_UTIL_H
#define STL_UTIL_H

namespace android {
namespace spirit {

template <class T>
class ContainerDeleter {
public:
  ContainerDeleter(T &container) : mContainer(container) {}
  ~ContainerDeleter() {
    for (auto *ptr : mContainer) {
      delete ptr;
    }
  }
private:
  T &mContainer;
};

} // namespace spirit
} // namespace android

#endif // STL_UTIL_H
