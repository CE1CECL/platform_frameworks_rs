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

LOCAL_PATH := frameworks/rs/driver
cl_runtime_path := $(LOCAL_PATH)/runtime

# C/LLVM-IR source files for the library
clcore_base_files := \
    runtime/rs_allocation.c \
    runtime/rs_cl.c \
    runtime/rs_core.c \
    runtime/rs_element.c \
    runtime/rs_f16_math.c \
    runtime/rs_mesh.c \
    runtime/rs_matrix.c \
    runtime/rs_program.c \
    runtime/rs_sample.c \
    runtime/rs_sampler.c \
    runtime/rs_convert.c \
    runtime/rs_quaternion.c

clcore_cflags := -Werror -Wall -Wextra \
	         -Iframeworks/rs/cpu_ref -DRS_DECLARE_EXPIRED_APIS

clcore_base_files_32 := \
    runtime/ll32/allocation.ll

clcore_base_files_64 := \
    runtime/ll64/allocation.ll

clcore_files := \
    $(clcore_base_files) \
    runtime/arch/generic.c

clcore_g_files := \
    runtime/rs_abi_debuginfo.c \
    runtime/arch/generic.c

clcore_files_32 := \
    $(clcore_base_files_32) \
    runtime/ll32/math.ll

clcore_files_64 := \
    $(clcore_base_files_64) \
    runtime/ll64/math.ll

clcore_neon_files := \
    $(clcore_base_files) \
    $(clcore_files_32) \
    runtime/arch/neon.ll \
    runtime/arch/clamp.c

clcore_arm64_files := \
    $(clcore_files_64) \
    runtime/arch/asimd.ll \
    runtime/arch/clamp.c

clcore_x86_files := \
    $(clcore_base_files) \
    runtime/arch/generic.c \
    runtime/arch/x86_sse2.ll \
    runtime/arch/x86_sse3.ll

# Grab the current value for $(RS_VERSION_DEFINE)
include frameworks/compile/slang/rs_version.mk

# Build the base version of the library
LOCAL_MODULE := libclcore_vendor.bc
LOCAL_CFLAGS += $(clcore_cflags)
LOCAL_SRC_FILES := $(clcore_base_files)
LOCAL_SRC_FILES_32 := $(clcore_files_32)
LOCAL_SRC_FILES_32 += runtime/arch/generic.c

ifeq ($(TARGET_ARCH),$(filter $(TARGET_ARCH),arm64))
LOCAL_SRC_FILES_64 := $(clcore_arm64_files)
LOCAL_CFLAGS_64 += -DARCH_ARM64_HAVE_NEON
else
LOCAL_SRC_FILES_64 := $(clcore_files_64)
LOCAL_SRC_FILES_64 += runtime/arch/generic.c
endif

include frameworks/rs/vendor_lib/module_install.mk
include $(LOCAL_PATH)/runtime/build_bc_lib.mk

# Build a debug version of the library
include $(CLEAR_VARS)

LOCAL_MODULE := libclcore_debug_vendor.bc
rs_debug_runtime := 1
LOCAL_CFLAGS += $(clcore_cflags)
LOCAL_SRC_FILES := $(clcore_base_files)
LOCAL_SRC_FILES_32 := $(clcore_files_32)
LOCAL_SRC_FILES_32 += runtime/arch/generic.c

ifeq ($(TARGET_ARCH),$(filter $(TARGET_ARCH),arm64))
LOCAL_SRC_FILES_64 := $(clcore_arm64_files)
LOCAL_CFLAGS_64 += -DARCH_ARM64_HAVE_NEON
else
LOCAL_SRC_FILES_64 := $(clcore_files_64)
LOCAL_SRC_FILES_64 += runtime/arch/generic.c
endif

include frameworks/rs/vendor_lib/module_install.mk
include $(LOCAL_PATH)/runtime/build_bc_lib.mk
rs_debug_runtime :=

# Build an optimized version of the library for x86 platforms (all have SSE2/3).
ifeq ($(TARGET_ARCH),$(filter $(TARGET_ARCH),x86 x86_64))
include $(CLEAR_VARS)

LOCAL_MODULE := libclcore_x86_vendor.bc
LOCAL_CFLAGS += $(clcore_cflags) -DARCH_X86_HAVE_SSSE3
LOCAL_SRC_FILES := $(clcore_x86_files)
LOCAL_SRC_FILES_32 := $(clcore_base_files_32)
LOCAL_SRC_FILES_64 := $(clcore_base_files_64)

include frameworks/rs/vendor_lib/module_install.mk
include $(LOCAL_PATH)/runtime/build_bc_lib.mk
endif

# Build a NEON-enabled version of the library (if possible)
# Only build on 32-bit, because we don't need a 64-bit NEON lib
ifeq ($(ARCH_ARM_HAVE_NEON),true)
  include $(CLEAR_VARS)

  LOCAL_32_BIT_ONLY := true

  LOCAL_MODULE := libclcore_neon_vendor.bc
  LOCAL_CFLAGS += $(clcore_cflags)
  LOCAL_SRC_FILES := $(clcore_neon_files)
  LOCAL_CFLAGS += -DARCH_ARM_HAVE_NEON

  include frameworks/rs/vendor_lib/module_install.mk
  include $(LOCAL_PATH)/runtime/build_bc_lib.mk
endif

# Build a version of the library with debug info
include $(CLEAR_VARS)

LOCAL_MODULE := libclcore_g_vendor.bc
rs_g_runtime := 1
LOCAL_CFLAGS += $(clcore_cflags)
LOCAL_CFLAGS += -g -O0
LOCAL_SRC_FILES := $(clcore_base_files) $(clcore_g_files)

ifeq ($(TARGET_ARCH),$(filter $(TARGET_ARCH),arm64))
LOCAL_CFLAGS_64 += -DARCH_ARM64_HAVE_NEON
endif

include frameworks/rs/vendor_lib/module_install.mk
include $(LOCAL_PATH)/runtime/build_bc_lib.mk
rs_g_runtime :=
