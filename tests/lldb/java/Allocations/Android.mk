LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)

LOCAL_PACKAGE_NAME := Allocations

LOCAL_SRC_FILES := $(call all-java-files-under, src) $(call all-renderscript-files-under, src)

#TODO(jeanluc) For all?
LOCAL_RENDERSCRIPT_FLAGS := -Wno-unused

include frameworks/rs/tests/lldb/java/common.mk
include $(BUILD_PACKAGE)
