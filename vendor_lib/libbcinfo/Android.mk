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

include $(CLEAR_VARS)
include frameworks/rs/vendor_lib/module_suffix.mk

LOCAL_PATH := frameworks/compile/libbcc/bcinfo

LOCAL_MODULE := libbcinfo$(rs_vendor_suffix)
LOCAL_PROPRIETARY_MODULE := true
LOCAL_MODULE_CLASS := SHARED_LIBRARIES
LOCAL_MODULE_TAGS := optional

local_cflags_for_libbcinfo := -Wall -Wno-unused-parameter -Werror
local_cflags_for_libbcinfo += -D__DISABLE_ASSERTS

include frameworks/compile/slang/rs_version.mk
local_cflags_for_libbcinfo += $(RS_VERSION_DEFINE)

#=====================================================================
# Root Path for Other Projects
#=====================================================================

LLVM_ROOT_PATH          := external/llvm
RS_ROOT_PATH            := frameworks/rs

libbcinfo_SRC_FILES := \
  BitcodeTranslator.cpp \
  BitcodeWrapper.cpp \
  MetadataExtractor.cpp

libbcinfo_C_INCLUDES := \
  $(LOCAL_PATH)/include \
  $(LOCAL_PATH)/../lib \
  $(RS_ROOT_PATH) \
  $(LOCAL_PATH)/../../slang

libbcinfo_STATIC_LIBRARIES := \
  libLLVMWrap \
  libLLVMBitReader_2_7 \
  libLLVMBitReader_3_0 \
  libLLVMBitWriter_3_2

libbcinfo_LLVM_STATIC_LIBRARIES := \
  libLLVMBitReader \
  libLLVMCore \
  libLLVMSupport

#=====================================================================
# Shared library for the target
#=====================================================================

LOCAL_SRC_FILES := $(libbcinfo_SRC_FILES)

LOCAL_CFLAGS += $(local_cflags_for_libbcinfo)

LOCAL_C_INCLUDES := $(libbcinfo_C_INCLUDES)

LOCAL_STATIC_LIBRARIES := $(libbcinfo_STATIC_LIBRARIES)

# Statically link-in the required LLVM libraries
LOCAL_STATIC_LIBRARIES += $(libbcinfo_LLVM_STATIC_LIBRARIES)

LOCAL_SHARED_LIBRARIES := liblog

# Export only the symbols in the bcinfo namespace.  In particular, do not
# export symbols from the LLVM libraries.
LOCAL_LDFLAGS += -Wl,--version-script,${LOCAL_PATH}/libbcinfo.map

include $(LLVM_DEVICE_BUILD_MK)
include $(LLVM_GEN_ATTRIBUTES_MK)
include $(BUILD_SHARED_LIBRARY)
