#ifndef TRANSFORMER_H
#define TRANSFORMER_H

#include <vector>

#include "deque_word_stream.h"
#include "instructions.h"
#include "visitor.h"

namespace android {
namespace spirit {

class Transformer : public DoNothingVisitor {
public:
  virtual ~Transformer() {}

  Module *applyTo(Module *m);
  std::vector<uint32_t> transformSerialize(Module *m);

  // Inserts a new instruction before the current instruction
  void insert(Instruction *);

#define HANDLE_INSTRUCTION(OPCODE, INST_CLASS)         \
  virtual Instruction *transform(INST_CLASS *inst) {   \
    return static_cast<Instruction*>(inst);            \
  }                                                    \
  virtual void visit(INST_CLASS *inst) {               \
    if (Instruction *transformed = transform(inst)) { \
      transformed->Serialize(mStream);                 \
    }                                                  \
  }
#include "instruction_dispatches_generated.h"
#undef HANDLE_INSTRUCTION

private:
  DequeWordStream mStream;
};

} // namespace spirit
} // namespace android

#endif // TRANSFORMER_H
