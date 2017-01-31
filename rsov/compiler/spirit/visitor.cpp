#include "visitor.h"

#include "instructions.h"
#include "module.h"

namespace android {
namespace spirit {

void DoNothingVisitor::visit(Entity *e) { e->accept(this); }

void DoNothingVisitor::visit(Module *m) { m->accept(this); }

void DoNothingVisitor::visit(EntryPointDefinition *entry) {
  entry->accept(this);
}

void DoNothingVisitor::visit(DebugInfoSection *dinfo) { dinfo->accept(this); }

void DoNothingVisitor::visit(AnnotationSection *a) { a->accept(this); }

void DoNothingVisitor::visit(GlobalSection *g) { g->accept(this); }
void DoNothingVisitor::visit(FunctionDeclaration *fdecl) {
  fdecl->accept(this);
}
void DoNothingVisitor::visit(Block *b) { b->accept(this); }
void DoNothingVisitor::visit(FunctionDefinition *fdef) { fdef->accept(this); }
void DoNothingVisitor::visit(Instruction *inst) { inst->accept(this); }
#define HANDLE_INSTRUCTION(OPCODE, INST_CLASS)                                 \
  void DoNothingVisitor::visit(INST_CLASS *) {}
#include "instruction_dispatches_generated.h"
#undef HANDLE_INSTRUCTION

} // namespace spirit
} // namespace android
