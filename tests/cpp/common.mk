LOCAL_MODULE_TAGS := tests

#LOCAL_SDK_VERSION := 21
#LOCAL_NDK_STL_VARIANT := stlport_static

LOCAL_CFLAGS := -std=c++11 -Werror
#LOCAL_LDFLAGS += -llog -ldl

intermediates := $(call intermediates-dir-for,STATIC_LIBRARIES,libRS,TARGET,)

LOCAL_C_INCLUDES += frameworks/rs/cpp
LOCAL_C_INCLUDES += frameworks/rs
LOCAL_C_INCLUDES += $(intermediates)

LOCAL_CLANG := true
