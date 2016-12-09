/*
 * Copyright 2016, The Android Open Source Project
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

namespace rs2spirv {

// Numeric value corresponds to the number of components.
enum class Coords : size_t { None = 0, X, XY, XYZ, Last = XYZ };

#define RSOV_WRAPPER_PREFIX "%__rsov_entry_"

struct KernelSignature {
  std::string returnType;
  std::string name;
  std::string argumentType;
  Coords coordsKind;

  inline void dump() const;

  inline std::string getWrapperName(void) const {
    return RSOV_WRAPPER_PREFIX + name;
  }

  inline std::string getWrapperName(const std::string suffix) const {
    return RSOV_WRAPPER_PREFIX + name + suffix;
  }

  static bool isWrapper(const llvm::StringRef &id) {
    return id.startswith(RSOV_WRAPPER_PREFIX);
  }

};

} // namespace rs2spirv

