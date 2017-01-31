#
# Copyright (C) 2017 The Android Open Source Project
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#      http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#

NDK_PREBUILTS := $(ANDROID_BUILD_TOP)/prebuilts/ndk/r13
SPIRV_TOOLS_PATH := $(NDK_PREBUILTS)/sources/third_party/shaderc/third_party/spirv-tools
SPIRV_HEADERS_PATH := $(SPIRV_TOOLS_PATH)/external/spirv-headers
SPIRV_CORE_GRAMMAR := $(SPIRV_HEADERS_PATH)/include/spirv/1.1/spirv.core.grammar.json

GEN= \
	instructions_generated.h\
	types_generated.h\
	opcodes_generated.h\
	instruction_dispatches_generated.h\
	enum_dispatches_generated.h\
	type_inst_dispatches_generated.h\
	const_inst_dispatches_generated.h\
	factory_methods_generated.h

FULL_GEN=$(addprefix $(PATH_TO_GENERATED)/,$(GEN))

$(FULL_GEN): $(SPIRV_CORE_GRAMMAR) $(GENERATOR)
	$(GENERATOR) $< --$(subst $(PATH_TO_GENERATED)/,,$(subst _generated.h,,$@)) $@
