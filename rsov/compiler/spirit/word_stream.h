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

#ifndef WORD_STREAM_H
#define WORD_STREAM_H

#include <stdint.h>

#include "core_defs.h"
#include "types_generated.h"

namespace android {
namespace spirit {

// TODO: this constant might be too small
constexpr uint32_t MAXIMUM_STRING_LITERAL_LENGTH = 256;

struct IdRef;
class Instruction;

class InputWordStream {
public:
  virtual ~InputWordStream() {}

  virtual bool empty() const = 0;
  virtual uint32_t operator*() = 0;
  virtual InputWordStream &operator>>(const Instruction **RHS) = 0;
  virtual InputWordStream &operator>>(uint32_t *RHS) = 0;
  virtual InputWordStream &operator>>(int *RHS) = 0;
  virtual InputWordStream &operator>>(OpCodeAndWordCount *codeCount) = 0;
  virtual InputWordStream &operator>>(LiteralContextDependentNumber *num) = 0;
  virtual InputWordStream &operator>>(IdRef *RHS) = 0;
  virtual InputWordStream &operator>>(PairLiteralIntegerIdRef *RHS) = 0;
  virtual InputWordStream &operator>>(PairIdRefLiteralInteger *RHS) = 0;
  virtual InputWordStream &operator>>(PairIdRefIdRef *RHS) = 0;
  virtual InputWordStream &operator>>(const char **str) = 0;
#define HANDLE_ENUM(Enum) virtual InputWordStream &operator>>(Enum *RHS) = 0;
#include "enum_dispatches_generated.h"
#undef HANDLE_ENUM
};

class OutputWordStream {
public:
  virtual ~OutputWordStream() {}

  virtual OutputWordStream &operator<<(const Instruction *RHS) = 0;
  virtual OutputWordStream &operator<<(const uint32_t RHS) = 0;
  virtual OutputWordStream &operator<<(const int RHS) = 0;
  virtual OutputWordStream &operator<<(const OpCodeAndWordCount codeCount) = 0;
  virtual OutputWordStream &
  operator<<(const LiteralContextDependentNumber &RHS) = 0;
  virtual OutputWordStream &operator<<(const IdRef &RHS) = 0;
  virtual OutputWordStream &operator<<(const PairLiteralIntegerIdRef &RHS) = 0;
  virtual OutputWordStream &operator<<(const PairIdRefLiteralInteger &RHS) = 0;
  virtual OutputWordStream &operator<<(const PairIdRefIdRef &RHS) = 0;
  virtual OutputWordStream &operator<<(const char *str) = 0;
#define HANDLE_ENUM(Enum) virtual OutputWordStream &operator<<(const Enum RHS) = 0;
#include "enum_dispatches_generated.h"
#undef HANDLE_ENUM
};

class WordStream : public InputWordStream, public OutputWordStream {
public:
  virtual ~WordStream() {}
};

} // namespace spirit
} // namespace android

#endif // WORD_STREAM_H
