#include "string_ows.h"

#include "instructions.h"

OutputWordStream &StringOWS::operator<<(const Instruction *RHS) {
  RHS->Serialize(*this);
  return *this;
}
