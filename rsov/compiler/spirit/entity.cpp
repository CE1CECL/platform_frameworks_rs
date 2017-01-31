#include "entity.h"

#include "instructions.h"
#include "visitor.h"
#include "word_stream.h"

namespace android {
namespace spirit {

void Entity::Serialize(OutputWordStream &OS) const {
  std::unique_ptr<IVisitor> v(
      CreateInstructionVisitor([&OS](Instruction *inst) -> void {
          inst->Serialize(OS);
      }));
  v->visit(const_cast<Entity *>(this));
}

} // namespace spirit
} // namespace android
