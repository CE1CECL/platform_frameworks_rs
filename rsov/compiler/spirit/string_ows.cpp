#include "string_ows.h"

#include "instructions.h"

namespace android {
namespace spirit {

OutputWordStream &StringOWS::operator<<(const Instruction *RHS) {
  RHS->Serialize(*this);
  return *this;
}

} // namespace spirit
} // namespace android
