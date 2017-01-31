#ifndef CORE_DEFS_H
#define CORE_DEFS_H

namespace android {
namespace spirit {

class Instruction;

typedef int32_t LiteralInteger;
typedef const char *LiteralString;
typedef union {
  int32_t intValue;
  int64_t longValue;
  float floatValue;
  double doubleValue;
} LiteralContextDependentNumber;
typedef uint32_t LiteralExtInstInteger;
typedef uint32_t LiteralSpecConstantOpInteger;
typedef uint32_t IdResult;

struct IdRef {
  IdRef() : mId(0), mInstruction(nullptr) {}
  IdRef(Instruction *inst);

  uint32_t mId;
  mutable Instruction *mInstruction;
};

// TODO: specialize these ref types
// TODO: should only reference type instructions
struct IdResultType : public IdRef {
  IdResultType() : IdRef() {}
  IdResultType(Instruction *inst) : IdRef(inst) {}
};

// TODO: should only reference int representing memory semeantics
struct IdMemorySemantics : public IdRef {};
// TODO: should only reference int representing scopes
struct IdScope : public IdRef {};

struct OpCodeAndWordCount {
  OpCodeAndWordCount() : mOpCode(0) {}
  OpCodeAndWordCount(uint32_t codeAndCount)
      : mOpCode((uint16_t)codeAndCount), mWordCount((uint32_t)(codeAndCount >> 16)) {}
  OpCodeAndWordCount(uint32_t opcode, uint32_t wordCount)
      : mOpCode((uint16_t)opcode), mWordCount((uint16_t)wordCount) {}

  operator uint32_t() const {
    return ((uint32_t)mWordCount << 16) | (uint32_t)mOpCode;
  }

  uint16_t mOpCode;
  uint16_t mWordCount;
};

} // namespace spirit
} // namespace android

#endif // CORE_DEFS_H
