LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)

LOCAL_PACKAGE_NAME := JavaDebugWaitAttach

LOCAL_SRC_FILES := $(call all-java-files-under, src) $(call all-renderscript-files-under, src)

include frameworks/rs/tests/lldb/java/common.mk
include $(BUILD_PACKAGE)
