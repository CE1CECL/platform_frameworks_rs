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

#ifndef DEQUE_WORD_STREAM_H
#define DEQUE_WORD_STREAM_H

#include "word_stream.h"

#include <deque>
#include <vector>

namespace android {
namespace spirit {

class DequeWordStream : public WordStream {
public:
  DequeWordStream() {}
  // DequeWordStream(std::vector<uint32_t> &&words) : mWords(words) {}
  // DequeWordStream(const std::vector<uint32_t> &words) : mWords(words.begin(), words.end()) {}
  template <class InputIterator>
    DequeWordStream(InputIterator first, InputIterator last) : mWords(first, last) {}

  bool empty() const override { return mWords.empty(); }

  uint32_t operator*() override { return mWords.front(); }

  DequeWordStream &operator<<(const uint32_t RHS) override {
    mWords.push_back(RHS);
    return *this;
  }

  DequeWordStream &operator>>(uint32_t *RHS) override {
    *RHS = mWords.front();
    mWords.pop_front();
    return *this;
  }

  DequeWordStream &operator>>(LiteralContextDependentNumber *RHS) override {
    // TODO: check context in the instruction class to decide the actual size.
    return *this >> (uint32_t *)(&RHS->intValue);
  }

  DequeWordStream &
  operator<<(const LiteralContextDependentNumber &RHS) override {
    // TODO: check context in the instruction class to decide the actual size.
    // TODO: maybe a word stream class should never take a context dependent
    // type as argument. Always take concrete types such as int32, int64, float,
    // double, etc.
    return *this << (uint32_t)(RHS.intValue);
  }

  DequeWordStream &operator<<(const char *str) override;

  DequeWordStream &operator>>(const char **str) override;

  std::deque<uint32_t>::const_iterator begin() const {
    return mWords.begin();
  }

  std::deque<uint32_t>::const_iterator end() const {
    return mWords.end();
  }

  std::vector<uint32_t> getWords() override {
    return std::vector<uint32_t>(begin(), end());
  }

private:
  std::deque<uint32_t> mWords;
};

} // namespace spirit
} // namespace android

#endif  // DEQUE_WORD_STREAM_H

