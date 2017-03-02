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

LOCAL_PATH:=frameworks/rs

LOCAL_MODULE := libRSDriver$(rs_vendor_suffix)
LOCAL_PROPRIETARY_MODULE := true

rs_base_CFLAGS := -Werror -Wall -Wextra \
	-Wno-unused-parameter -Wno-unused-variable

ifneq ($(OVERRIDE_RS_DRIVER),)
  rs_base_CFLAGS += -DOVERRIDE_RS_DRIVER=$(OVERRIDE_RS_DRIVER)
endif

ifneq ($(DISABLE_RS_64_BIT_DRIVER),)
  rs_base_CFLAGS += -DDISABLE_RS_64_BIT_DRIVER
endif

ifeq ($(RS_FIND_OFFSETS), true)
  rs_base_CFLAGS += -DRS_FIND_OFFSETS
endif

LOCAL_SRC_FILES:= \
	driver/rsdAllocation.cpp \
	driver/rsdBcc.cpp \
	driver/rsdCore.cpp \
	driver/rsdElement.cpp \
	driver/rsdRuntimeStubs.cpp \
	driver/rsdSampler.cpp \
	driver/rsdScriptGroup.cpp \
	driver/rsdType.cpp


LOCAL_SHARED_LIBRARIES += libRS_internal$(rs_vendor_suffix) libRSCpuRef$(rs_vendor_suffix)
LOCAL_SHARED_LIBRARIES += liblog libnativewindow

LOCAL_SHARED_LIBRARIES += libbcinfo$(rs_vendor_suffix)

LOCAL_C_INCLUDES += frameworks/compile/libbcc/include

LOCAL_CFLAGS += $(rs_base_CFLAGS)
LOCAL_CFLAGS += -DRS_VENDOR_LIB

include $(BUILD_SHARED_LIBRARY)

# Build rsg-generator_vendor ====================
include $(CLEAR_VARS)

LOCAL_MODULE := rsg-generator$(rs_vendor_suffix)

# These symbols are normally defined by BUILD_XXX, but we need to define them
# here so that local-intermediates-dir works.

LOCAL_IS_HOST_MODULE := true
LOCAL_MODULE_CLASS := EXECUTABLES
intermediates := $(local-intermediates-dir)

LOCAL_SRC_FILES:= \
    spec.l \
    rsg_generator.c

LOCAL_CXX_STL := none
LOCAL_SANITIZE := never

include $(BUILD_HOST_EXECUTABLE)

RSG_GENERATOR_VENDOR:=$(LOCAL_BUILT_MODULE)

include $(CLEAR_VARS)

LOCAL_MODULE := libRS_internal$(rs_vendor_suffix)
LOCAL_PROPRIETARY_MODULE := true

LOCAL_MODULE_CLASS := SHARED_LIBRARIES
generated_sources:= $(local-generated-sources-dir)

# Generate custom headers

GEN := $(addprefix $(generated_sources)/, \
            rsgApiStructs.h \
            rsgApiFuncDecl.h \
        )

$(GEN) : PRIVATE_PATH := $(LOCAL_PATH)
$(GEN) : PRIVATE_CUSTOM_TOOL = cat $(PRIVATE_PATH)/rs.spec | $(RSG_GENERATOR_VENDOR) $< $@
$(GEN) : $(RSG_GENERATOR_VENDOR) $(LOCAL_PATH)/rs.spec
$(GEN): $(generated_sources)/%.h : $(LOCAL_PATH)/%.h.rsg
	$(transform-generated-source)

# used in jni/Android.mk
rs_generated_source += $(GEN)
LOCAL_GENERATED_SOURCES += $(GEN)

# Generate custom source files

GEN := $(addprefix $(generated_sources)/, \
            rsgApi.cpp \
            rsgApiReplay.cpp \
        )

$(GEN) : PRIVATE_PATH := $(LOCAL_PATH)
$(GEN) : PRIVATE_CUSTOM_TOOL = cat $(PRIVATE_PATH)/rs.spec | $(RSG_GENERATOR_VENDOR) $< $@
$(GEN) : $(RSG_GENERATOR_VENDOR) $(LOCAL_PATH)/rs.spec
$(GEN): $(generated_sources)/%.cpp : $(LOCAL_PATH)/%.cpp.rsg
	$(transform-generated-source)

# used in jni/Android.mk
rs_generated_source += $(GEN)

LOCAL_GENERATED_SOURCES += $(GEN)

LOCAL_SRC_FILES:= \
	rsApiAllocation.cpp \
	rsApiContext.cpp \
	rsApiDevice.cpp \
	rsApiElement.cpp \
	rsApiType.cpp \
	rsAllocation.cpp \
	rsComponent.cpp \
	rsContext.cpp \
	rsClosure.cpp \
	rsCppUtils.cpp \
	rsDevice.cpp \
	rsDriverLoader.cpp \
	rsElement.cpp \
	rsFifoSocket.cpp \
	rsGrallocConsumer.cpp \
	rsObjectBase.cpp \
	rsMatrix2x2.cpp \
	rsMatrix3x3.cpp \
	rsMatrix4x4.cpp \
	rsMutex.cpp \
	rsSampler.cpp \
	rsScript.cpp \
	rsScriptC.cpp \
	rsScriptC_Lib.cpp \
	rsScriptGroup.cpp \
	rsScriptGroup2.cpp \
	rsScriptIntrinsic.cpp \
	rsSignal.cpp \
	rsStream.cpp \
	rsThreadIO.cpp \
	rsType.cpp

LOCAL_SHARED_LIBRARIES += liblog libdl libmediandk libnativewindow

LOCAL_SHARED_LIBRARIES += libbcinfo$(rs_vendor_suffix)

LOCAL_CFLAGS += $(rs_base_CFLAGS)
LOCAL_CFLAGS += -DRS_VENDOR_LIB

LOCAL_C_INCLUDES += frameworks/compile/libbcc/bcinfo/include
LOCAL_C_INCLUDES += frameworks/av/include/ndk

# These runtime modules, including libcompiler_rt.so, are required for
# RenderScript.
LOCAL_REQUIRED_MODULES := \
	libclcore$(rs_vendor_suffix).bc \
	libclcore_debug$(rs_vendor_suffix).bc \
	libclcore_g$(rs_vendor_suffix).bc \
	libcompiler_rt \
	ld.mc$(rs_vendor_suffix) \
	bcc$(rs_vendor_suffix)

LOCAL_REQUIRED_MODULES_x86 += libclcore_x86$(rs_vendor_suffix).bc
LOCAL_REQUIRED_MODULES_x86_64 += libclcore_x86$(rs_vendor_suffix).bc

ifeq ($(ARCH_ARM_HAVE_NEON),true)
  LOCAL_REQUIRED_MODULES_arm += libclcore_neon$(rs_vendor_suffix).bc
endif

LOCAL_MODULE_TAGS := optional

include $(BUILD_SHARED_LIBRARY)
