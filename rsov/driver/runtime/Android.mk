LOCAL_PATH := $(call my-dir)

clcore_cflags := -Werror -Wall -Wextra

#clcore_clfags += -Iframeworks/rs/cpu_ref -DRS_DECLARE_EXPIRED_APIS

# Grab the current value for $(RS_VERSION_DEFINE)
include frameworks/compile/slang/rs_version.mk

# Build the base version of the library
include $(CLEAR_VARS)

LOCAL_MODULE := libclcore_rsov.bc
LOCAL_CFLAGS += $(clcore_cflags)
LOCAL_SRC_FILES := clcore.ll

ifeq ($(TARGET_ARCH),$(filter $(TARGET_ARCH),arm64))
else
endif

include $(LOCAL_PATH)/build_bc_lib.mk
