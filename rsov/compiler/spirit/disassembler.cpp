#include <iomanip>
#include <iostream>

#include "deque_word_stream.h"
#include "file_utils.h"
#include "instructions.h"
#include "module.h"
#include "string_ows.h"
#include "visitor.h"

class DisassembleVisitor : public DoNothingVisitor {
  void visit(DebugInfoSection *dinfo) override {
    std::cout << "\n;; Debug info\n\n";

    DoNothingVisitor::visit(dinfo);
  }

  void visit(AnnotationSection *annotations) override {
    std::cout << "\n;; Annotations\n\n";

    DoNothingVisitor::visit(annotations);
  }

  void visit(GlobalSection *globals) override {
    std::cout << "\n;; Globals: types, constants, and global variables\n\n";

    DoNothingVisitor::visit(globals);
  }

  void visit(FunctionDefinition *fd) override {
    static bool first = true;
    if (first) {
      std::cout << "\n;; Function definitions\n\n";
      first = false;
    }
    DoNothingVisitor::visit(fd);
    std::cout << std::endl;
  }

#define HANDLE_INSTRUCTION(OPCODE, INST_CLASS)                                 \
  void visit(INST_CLASS *) override;
#include "instruction_dispatches_generated.h"
#undef HANDLE_INSTRUCTION
};

#define HANDLE_INSTRUCTION(OPCODE, INST_CLASS)                                 \
  void DisassembleVisitor::visit(INST_CLASS *inst) {                           \
    std::string opnds;                                                         \
    StringOWS sows(opnds);                                                     \
    if (inst->hasResult()) {                                                   \
      std::cout << std::right << std::setw(13) << inst->getId() << " = ";      \
    } else {                                                                   \
      std::cout << std::setw(16) << "";                                        \
    }                                                                          \
    inst->Serialize(sows);                                                     \
    std::cout << std::left << std::setw(24) << #OPCODE << opnds << std::endl;  \
  }
#include "instruction_dispatches_generated.h"
#undef HANDLE_INSTRUCTION

int main(int argc, char *argv[]) {
  auto words = readFile<uint32_t>(argv[1]);
  std::unique_ptr<InputWordStream> IS(new DequeWordStream(std::move(words)));
  Module *m = ::Deserialize<Module>(*IS);
  if (!m) {
    return -1;
  }

  DisassembleVisitor v;
  IVisitor *p = &v;
  p->visit(m);

  return 0;
}
