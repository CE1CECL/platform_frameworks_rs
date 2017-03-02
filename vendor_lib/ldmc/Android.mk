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

LOCAL_PATH:= frameworks/compile/mclinker/tools/mcld

LOCAL_MODULE := ld.mc_vendor
LOCAL_MODULE_CLASS := EXECUTABLES

MCLD_ROOT_PATH = frameworks/compile/mclinker
LOCAL_MODULE_TAGS := optional

# Set up common build variables
# =====================================================

MCLD_C_INCLUDES := $(LOCAL_PATH)/include

MCLD_SRC_FILES := \
  Main.cpp

MCLD_WHOLE_STATIC_LIBRARIES := \
  libmcldADT \
  libmcldCore \
  libmcldFragment \
  libmcldLD \
  libmcldLDVariant \
  libmcldMC \
  libmcldObject \
  libmcldScript \
  libmcldSupport \
  libmcldTarget

MCLD_SHARED_LIBRARIES := libLLVM

# Collect target specific code generation libraries
MCLD_ARM_LIBS := libmcldARMTarget libmcldARMInfo
MCLD_AARCH64_LIBS := libmcldAArch64Target libmcldAArch64Info
MCLD_MIPS_LIBS := libmcldMipsTarget libmcldMipsInfo
MCLD_X86_LIBS := libmcldX86Target libmcldX86Info

# Executable for the device
# =====================================================
include $(LLVM_ROOT_PATH)/llvm.mk
include $(CLEAR_TBLGEN_VARS)

LOCAL_SRC_FILES := $(MCLD_SRC_FILES)
LOCAL_WHOLE_STATIC_LIBRARIES := $(MCLD_WHOLE_STATIC_LIBRARIES)

# Add target specific code generation libraries
ifeq ($(TARGET_ARCH), arm)
  LOCAL_WHOLE_STATIC_LIBRARIES += $(MCLD_ARM_LIBS)
endif

# Include ARM libs to enable 32-bit linking on AARCH64 targets
ifeq ($(TARGET_ARCH), arm64)
  LOCAL_WHOLE_STATIC_LIBRARIES += $(MCLD_AARCH64_LIBS) \
                                  $(MCLD_ARM_LIBS)
endif

ifneq (, $(findstring mips,$(TARGET_ARCH)))
  LOCAL_WHOLE_STATIC_LIBRARIES += $(MCLD_MIPS_LIBS)
endif

# Add x86 libraries for both x86 and x86_64 targets
ifneq (, $(findstring x86,$(TARGET_ARCH)))
  LOCAL_WHOLE_STATIC_LIBRARIES += $(MCLD_X86_LIBS)
ifeq ($(BUILD_ARM_FOR_X86),true)
  LOCAL_WHOLE_STATIC_LIBRARIES += $(MCLD_ARM_LIBS) \
                                  $(MCLD_AARCH64_LIBS)
endif
endif


# zlib's libnames are different for the host and target.
# For the target, it is the standard libz
LOCAL_SHARED_LIBRARIES := $(MCLD_SHARED_LIBRARIES) libz

# Build Options.inc from Options.td for the device
intermediates := $(call local-generated-sources-dir)
LOCAL_GENERATED_SOURCES += $(intermediates)/Options.inc
$(intermediates)/Options.inc: $(LOCAL_PATH)/Options.td $(LLVM_ROOT_PATH)/include/llvm/Option/OptParser.td $(LLVM_TBLGEN)
	$(call transform-device-td-to-out,opt-parser-defs)

include $(LLVM_DEVICE_BUILD_MK)

# The three inline options together reduce libbcc.so almost 1MB.
# We move them from global build/core/combo/TARGET_linux-arm.mk
# to here.
LOCAL_CFLAGS := \
  -DANDROID_TARGET_BUILD \
  -finline-functions \
  -include $(MCLD_ROOT_PATH)/include/mcld/Config/Config.h \
  $(LOCAL_CFLAGS)

LOCAL_CPPFLAGS := \
  $(LOCAL_CPPFLAGS) \
  -Wall \
  -Wno-unused-parameter \
  -Wno-unused-private-field \
  -Wno-unused-const-variable \
  -Werror

ifeq ($(MCLD_ENABLE_ASSERTION),true)
  LOCAL_CPPFLAGS += \
    -D_DEBUG \
    -UNDEBUG
endif

ifeq ($(HOST_OS),darwin)
LOCAL_CFLAGS += -DDARWIN_FLEX=1
endif

ifeq ($(BUILD_ARM_FOR_X86),true)
LOCAL_CFLAGS_x86 += -DPROVIDE_ARM_CODEGEN -DFORCE_BUILD_ARM
LOCAL_CFLAGS_x86_64 += -DPROVIDE_ARM_CODEGEN -DFORCE_BUILD_ARM
endif

# Make sure bionic is first so we can include system headers.
LOCAL_C_INCLUDES := \
  bionic \
  external/libcxx/include \
  external/libcxxabi/include \
  $(MCLD_ROOT_PATH)/include \
  $(LLVM_ROOT_PATH) \
  $(LLVM_ROOT_PATH)/include \
  $(LLVM_ROOT_PATH)/device/include \
  $(LOCAL_C_INCLUDES)

include frameworks/rs/vendor_lib/module_install.mk
include $(BUILD_EXECUTABLE)
