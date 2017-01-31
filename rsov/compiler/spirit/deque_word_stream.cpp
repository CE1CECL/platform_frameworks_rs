#include "deque_word_stream.h"

#include "instructions.h"
#include "module.h"

namespace android {
namespace spirit {

template <> Instruction *Deserialize<Instruction>(InputWordStream &IS);

DequeWordStream &DequeWordStream::operator<<(const char *str) {
  const char *p = str;
  size_t count = 0;
  while (*p && count < MAXIMUM_STRING_LITERAL_LENGTH) {
    uint32_t *p1 = (uint32_t *)p;
    char *q = (char *)(p1 + 1);
    while (p < q && *p) {
      p++;
      count++;
    }
    if (!*p) {
      uint32_t word = 0;
      char *dst = (char *)&word;
      for (char *src = (char *)p1; src < p; src++, dst++) {
        *dst = *src;
      }
      mWords.push_back(word);
      if (p == q) {
        mWords.push_back(0U);
      }
      break;
    }
    mWords.push_back(*p1);
  }
  return *this;
}

namespace {

union WordAndBytes {
  uint32_t word;
  uint8_t bytes[4];
};

} // anonymous namespace

DequeWordStream &DequeWordStream::operator>>(const char **str) {
  std::string tmp;
  size_t count = 0;
  char c;
  do {
    WordAndBytes wb;
    wb.word = mWords.front();
    mWords.pop_front();
    for (int i = 0;
         i < 4 && (c = wb.bytes[i]) && count < MAXIMUM_STRING_LITERAL_LENGTH;
         i++, count++) {
      tmp.push_back(c);
    }
  } while (c && count < MAXIMUM_STRING_LITERAL_LENGTH);
  char *p = new char[count + 1];
  size_t length = tmp.copy(p, count);
  p[length] = 0;
  *str = p;
  return *this;
}

DequeWordStream &DequeWordStream::operator<<(const Instruction *RHS) {
  RHS->Serialize(*this);
  return *this;
}

DequeWordStream &DequeWordStream::operator>>(const Instruction **RHS) {
  *RHS = Deserialize<Instruction>(*this);
  return *this;
}

DequeWordStream &DequeWordStream::operator<<(const IdRef &RHS) {
  mWords.push_back(RHS.mId);
  return *this;
}

DequeWordStream &DequeWordStream::operator>>(IdRef *RHS) {
  RHS->mId = mWords.front();
  // The referred instruction will be resolved later towards the end of the
  // deserialization of the module after all instructions have been
  // deserialized.
  // It cannot be resolved here because it may be a forward reference.
  RHS->mInstruction = nullptr;
  mWords.pop_front();
  return *this;
}

} // namespace spirit
} // namespace android
