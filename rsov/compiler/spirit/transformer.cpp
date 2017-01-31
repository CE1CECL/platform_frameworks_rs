#include "transformer.h"

#include "module.h"

namespace android {
namespace spirit {

Module *Transformer::applyTo(Module *m) {
  // TODO fix Module::accept() to have the header serialization code there
  m->SerializeHeader(mStream);
  m->accept(this);
  return Deserialize<Module>(mStream);
}

std::vector<uint32_t> Transformer::transformSerialize(Module *m) {
  m->SerializeHeader(mStream);
  m->accept(this);
  return std::vector<uint32_t>(mStream.begin(), mStream.end());
}

void Transformer::insert(Instruction *inst) {
  // TODO: warn on nullptr inst
  inst->Serialize(mStream);
}

} // namespace spirit
} // namespace android
