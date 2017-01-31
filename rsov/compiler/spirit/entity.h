#ifndef ENTITY_H
#define ENTITY_H

#include <memory>
#include <vector>

namespace android {
namespace spirit {

class Builder;
class InputWordStream;
class IVisitor;
class OutputWordStream;

class Entity {
public:
  Entity() {}
  Entity(Builder *b) : mBuilder(b) {}

  virtual ~Entity() {}

  virtual void accept(IVisitor *visitor) = 0;
  virtual bool DeserializeInternal(InputWordStream &IS) = 0;
  virtual void Serialize(OutputWordStream &OS) const;
  virtual void dump() const {}

  void setBuilder(Builder *builder) { mBuilder = builder; }

protected:
  Builder *mBuilder;
};

template <typename T> T *Deserialize(InputWordStream &IS) {
  std::unique_ptr<T> entity(new T());
  if (!entity->DeserializeInternal(IS)) {
    return nullptr;
  }
  return entity.release();
}

template <class T>
void DeserializeZeroOrMore(InputWordStream &IS, std::vector<T *> &all) {
  while (auto entity = Deserialize<T>(IS)) {
    all.push_back(entity);
  }
}

} // namespace spirit
} // namespace android

#endif // ENTITY_H
