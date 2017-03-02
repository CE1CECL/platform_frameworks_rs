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

LOCAL_PATH:= frameworks/compile/libbcc/tools/bcc
include frameworks/rs/vendor_lib/module_suffix.mk

LOCAL_MODULE := bcc$(rs_vendor_suffix)
LOCAL_PROPRIETARY_MODULE := true
LOCAL_MODULE_CLASS := EXECUTABLES

LOCAL_SRC_FILES := Main.cpp

LOCAL_SHARED_LIBRARIES := liblog libLLVM
LOCAL_SHARED_LIBRARIES += libbcinfo$(rs_vendor_suffix) libbcc$(rs_vendor_suffix)

include frameworks/compile/slang/rs_version.mk

LOCAL_CFLAGS := \
  -Wall \
  -Wno-unused-parameter \
  -Werror \
  -DTARGET_BUILD \
  $(RS_VERSION_DEFINE) \
  -D__DISABLE_ASSERTS

#=====================================================================
# Root Path for Other Projects
#=====================================================================

LLVM_ROOT_PATH          := external/llvm
RS_ROOT_PATH            := frameworks/rs
LIBBCC_ROOT_PATH	:= frameworks/compile/libbcc
include $(LLVM_ROOT_PATH)/llvm.mk

#=====================================================================
# Architecture Selection
#=====================================================================
# Note: We should only use -DFORCE_ARCH_CODEGEN on target build.
# For the host build, we will include as many architecture as possible,
# so that we can test the execution engine easily.

LOCAL_MODULE_TARGET_ARCH := $(LLVM_SUPPORTED_ARCH)

include frameworks/compile/libbcc/libbcc-targets.mk

LOCAL_C_INCLUDES := \
  $(LIBBCC_ROOT_PATH)/include \
  $(LIBBCC_ROOT_PATH)/bcinfo/include \
  $(RS_ROOT_PATH) \
  $(LLVM_ROOT_PATH)/include \
  $(LLVM_ROOT_PATH)/device/include \
  $(LOCAL_C_INCLUDES)

include $(LLVM_DEVICE_BUILD_MK)
include $(BUILD_EXECUTABLE)
