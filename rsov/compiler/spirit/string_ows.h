#ifndef STRING_OWS_H
#define STRING_OWS_H

#include <string>

#include "core_defs.h"
#include "word_stream.h"

namespace android {
namespace spirit {

class StringOWS : public OutputWordStream {
public:
  StringOWS(std::string &str) : mStr(str) {}

  OutputWordStream &operator<<(const Instruction *RHS) override;

  OutputWordStream &operator<<(const uint32_t RHS) override {
    mStr += " ";
    mStr += std::to_string(RHS);
    return *this;
  }

  OutputWordStream &operator<<(const int RHS) override {
    mStr += " ";
    mStr += std::to_string(RHS);
    return *this;
  }

  OutputWordStream &operator<<(const OpCodeAndWordCount) override {
    // ignore opcode and word count;
    return *this;
  }

  OutputWordStream &
  operator<<(const LiteralContextDependentNumber &RHS) override {
    mStr += " ";
    mStr += std::to_string(RHS.intValue);
    return *this;
  }

  OutputWordStream &operator<<(const IdRef &RHS) override {
    mStr += " %";
    mStr += std::to_string(RHS.mId);
    return *this;
  }
  OutputWordStream &operator<<(const PairLiteralIntegerIdRef &RHS) override {
    return *this << RHS.mField0 << RHS.mField1;
  }

  OutputWordStream &operator<<(const PairIdRefLiteralInteger &RHS) override {
    return *this << RHS.mField0 << RHS.mField1;
  }

  OutputWordStream &operator<<(const PairIdRefIdRef &RHS) override {
    return *this << RHS.mField0 << RHS.mField1;
  }

  OutputWordStream &operator<<(const char *str) override {
    mStr += " \"";
    mStr += str;
    mStr += "\"";
    return *this;
  }

#define HANDLE_ENUM(Enum)                                        \
  OutputWordStream &operator<<(const Enum RHS) override {        \
    return *this << static_cast<uint32_t>(RHS);                  \
  }
#include "enum_dispatches_generated.h"
#undef HANDLE_ENUM
private:
  std::string &mStr;
};

} // namespace spirit
} // namespace android

#endif // STRING_OWS_H
