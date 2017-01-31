#include "entity.h"

#include <iostream>

#include "instructions.h"
#include "visitor.h"
#include "word_stream.h"

void Entity::Serialize(OutputWordStream &OS) const {
  std::unique_ptr<IVisitor> v(
      CreateInstructionVisitor([&OS](Instruction *inst) -> void {
          if (inst->mCodeAndCount.mWordCount == 0) {
            inst->mCodeAndCount.mWordCount = inst->getWordCount();
          }
          inst->Serialize(OS);
      }));
  v->visit(const_cast<Entity *>(this));
}

#if 0
void Entity::dump() const {
  std::cout << "Entity " << this << std::endl;
}
#endif
