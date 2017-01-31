/*
 * Copyright 2017, The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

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
