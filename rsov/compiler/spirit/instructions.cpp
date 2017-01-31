#include "instructions.h"

#include <iostream>

#include "visitor.h"

namespace android {
namespace spirit {

void Instruction::accept(IVisitor *v) { v->visit(this); }

void Instruction::dump() const {
  std::cout << "OpCode: " << mCodeAndCount.mOpCode
            << " WordCount: " << mCodeAndCount.mWordCount;
  if (!mExtraOperands.empty()) {
    std::cout << " Extra operands:";
    for (auto w : mExtraOperands) {
      std::cout << " " << std::hex << w << std::dec;
    }
  }
  std::cout << std::endl;
}

DecorateInst *Instruction::decorate(Decoration decor) {
  if (mCodeAndCount.mOpCode == OpDecorate) {
    return nullptr;;
  }

  DecorateInst *decorInst = new DecorateInst(this, decor);

  mDecorations.push_back(decorInst);

  return decorInst;
}

MemberDecorateInst *Instruction::memberDecorate(int member, Decoration decor) {
  if (mCodeAndCount.mOpCode != OpTypeStruct) {
    // TODO: report an error
    return nullptr;
  }

  MemberDecorateInst *decorInst = new MemberDecorateInst(this, member, decor);

  mDecorations.push_back(decorInst);

  return decorInst;
}

} // namespace spirit
} // namespace android
