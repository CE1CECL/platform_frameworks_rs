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

LOCAL_PATH:=frameworks/rs/cpu_ref

LOCAL_MODULE := libRSCpuRef$(rs_vendor_suffix)
LOCAL_PROPRIETARY_MODULE := true

LOCAL_MODULE_TARGET_ARCH := arm mips mips64 x86 x86_64 arm64

LOCAL_SRC_FILES:= \
        rsCpuCore.cpp \
        rsCpuExecutable.cpp \
        rsCpuScript.cpp \
        rsCpuRuntimeMath.cpp \
        rsCpuScriptGroup.cpp \
        rsCpuScriptGroup2.cpp \
        rsCpuIntrinsic.cpp \
        rsCpuIntrinsic3DLUT.cpp \
        rsCpuIntrinsicBLAS.cpp \
        rsCpuIntrinsicBlend.cpp \
        rsCpuIntrinsicBlur.cpp \
        rsCpuIntrinsicColorMatrix.cpp \
        rsCpuIntrinsicConvolve3x3.cpp \
        rsCpuIntrinsicConvolve5x5.cpp \
        rsCpuIntrinsicHistogram.cpp \
        rsCpuIntrinsicResize.cpp \
        rsCpuIntrinsicLUT.cpp \
        rsCpuIntrinsicYuvToRGB.cpp

LOCAL_CFLAGS_arm64 += -DARCH_ARM_USE_INTRINSICS -DARCH_ARM64_USE_INTRINSICS -DARCH_ARM64_HAVE_NEON

ifeq ($(RS_DISABLE_A53_WORKAROUND),true)
LOCAL_CFLAGS_arm64 += -DDISABLE_A53_WORKAROUND
endif

LOCAL_SRC_FILES_arm64 += \
    rsCpuIntrinsics_advsimd_3DLUT.S \
    rsCpuIntrinsics_advsimd_Convolve.S \
    rsCpuIntrinsics_advsimd_Blur.S \
    rsCpuIntrinsics_advsimd_ColorMatrix.S \
    rsCpuIntrinsics_advsimd_Resize.S \
    rsCpuIntrinsics_advsimd_YuvToRGB.S \
    rsCpuIntrinsics_advsimd_Blend.S

ifeq ($(ARCH_ARM_HAVE_NEON),true)
    LOCAL_CFLAGS_arm += -DARCH_ARM_HAVE_NEON
endif

ifeq ($(ARCH_ARM_HAVE_VFP),true)
    LOCAL_CFLAGS_arm += -DARCH_ARM_HAVE_VFP -DARCH_ARM_USE_INTRINSICS
    LOCAL_SRC_FILES_arm += \
    rsCpuIntrinsics_neon_3DLUT.S \
    rsCpuIntrinsics_neon_Blend.S \
    rsCpuIntrinsics_neon_Blur.S \
    rsCpuIntrinsics_neon_Convolve.S \
    rsCpuIntrinsics_neon_ColorMatrix.S \
    rsCpuIntrinsics_neon_Resize.S \
    rsCpuIntrinsics_neon_YuvToRGB.S \

    LOCAL_ASFLAGS_arm := -mfpu=neon
endif

ifeq ($(ARCH_X86_HAVE_SSSE3),true)
    LOCAL_CFLAGS_x86 += -DARCH_X86_HAVE_SSSE3
    LOCAL_SRC_FILES_x86 += \
    rsCpuIntrinsics_x86.cpp
    LOCAL_CFLAGS_x86_64 += -DARCH_X86_HAVE_SSSE3
    LOCAL_SRC_FILES_x86_64 += \
    rsCpuIntrinsics_x86.cpp
endif

LOCAL_SHARED_LIBRARIES += libRS_internal$(rs_vendor_suffix)
LOCAL_SHARED_LIBRARIES += libbcinfo$(rs_vendor_suffix) libblas$(rs_vendor_suffix)
LOCAL_STATIC_LIBRARIES := libbnnmlowp liblog libz

LOCAL_C_INCLUDES += frameworks/compile/libbcc/include
LOCAL_C_INCLUDES += frameworks/compile/libbcc/bcinfo/include
LOCAL_C_INCLUDES += frameworks/rs
LOCAL_C_INCLUDES += external/cblas/include
LOCAL_C_INCLUDES += external/gemmlowp/eight_bit_int_gemm
LOCAL_C_INCLUDES += external/zlib

include frameworks/compile/libbcc/libbcc-targets.mk

LOCAL_CFLAGS += $(rs_base_CFLAGS)
LOCAL_CFLAGS += -DRS_VENDOR_LIB

include $(BUILD_SHARED_LIBRARY)
