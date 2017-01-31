#
# Copyright (C) 2016 The Android Open Source Project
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

LOCAL_PATH := $(call my-dir)
SPIRV_HEADERS_PATH := $(LOCAL_PATH)/../../../../../external/shaderc/spirv-headers

SPIRIT_SRCS := \
	builder.cpp\
	deque_word_stream.cpp\
	entity.cpp\
	instructions.cpp\
	module.cpp\
	string_ows.cpp\
	visitor.cpp\

GENERATOR_RULES := $(LOCAL_PATH)/generate.mk

LIBNAME = libspirit

#=====================================================================
# Host shared library libspirit.so
#=====================================================================

# Don't build for unbundled branches
ifeq (,$(TARGET_BUILD_APPS))

include $(CLEAR_VARS)

LOCAL_SRC_FILES := $(SPIRIT_SRCS)
#LOCAL_C_INCLUDES := $(SPIRIT_INCLUDES)

LOCAL_MODULE := $(LIBNAME)
LOCAL_MULTILIB := first
LOCAL_MODULE_CLASS := SHARED_LIBRARIES

PATH_TO_GENERATED := $(local-generated-sources-dir)
GENERATOR := $(LOCAL_PATH)/generate.py

include $(GENERATOR_RULES)

LOCAL_GENERATED_SOURCES := $(FULL_GEN)

LOCAL_C_INCLUDES += $(PATH_TO_GENERATED)

LOCAL_EXPORT_INCLUDES := $(LOCAL_PATH) $(PATH_TO_GENERATED)

include $(BUILD_HOST_SHARED_LIBRARY)

endif # Don't build in unbundled branches

#=====================================================================
# Tests for host shared library
#=====================================================================

include $(CLEAR_VARS)
include $(CLEAR_TBLGEN_VARS)

LOCAL_SRC_FILES := \
  builder_test.cpp \
  module_test.cpp \
  instructions_test.cpp \

#LOCAL_C_INCLUDES := \

LOCAL_STATIC_LIBRARIES := \
  libgmock \
  libgmock_main \
  libgtest \

LOCAL_SHARED_LIBRARIES := $(LIBNAME)

# End protobuf section

LOCAL_MODULE := $(LIBNAME)_test

LOCAL_MODULE_TAGS := tests

LOCAL_MODULE_CLASS := EXECUTABLES

#LOCAL_MODULE_TARGET_ARCH := arm x86 mips

LOCAL_C_INCLUDES += $(PATH_TO_GENERATED)

include $(BUILD_HOST_EXECUTABLE)

#=====================================================================
# Device shared library libspirit.so
#=====================================================================

include $(CLEAR_VARS)
include $(CLEAR_TBLGEN_VARS)

LOCAL_SRC_FILES := $(SPIRIT_SRCS)

LOCAL_C_INCLUDES := $(SPIRIT_INCLUDES)

LOCAL_MODULE := $(LIBNAME)
LOCAL_MODULE_CLASS := SHARED_LIBRARIES

LOCAL_SHARED_LIBRARIES +=

PATH_TO_GENERATED := $(local-generated-sources-dir)
GENERATOR := $(LOCAL_PATH)/generate.py

include $(GENERATOR_RULES)

LOCAL_GENERATED_SOURCES := $(FULL_GEN)

LOCAL_C_INCLUDES += $(PATH_TO_GENERATED)

LOCAL_CFLAGS := -Wno-error=non-virtual-dtor

LOCAL_EXPORT_INCLUDES := $(LOCAL_PATH) $(PATH_TO_GENERATED)

include $(BUILD_SHARED_LIBRARY)

