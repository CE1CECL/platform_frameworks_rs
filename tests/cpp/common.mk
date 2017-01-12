LOCAL_MODULE_TAGS := tests

#TODO(jeanluc) These are defined in some of the subtests.  Should we use these for all?
#LOCAL_SDK_VERSION := 21
#LOCAL_NDK_STL_VARIANT := stlport_static
#LOCAL_LDFLAGS += -llog -ldl

LOCAL_CFLAGS := -std=c++11 -Werror

intermediates := $(call intermediates-dir-for,STATIC_LIBRARIES,libRS,TARGET,)

LOCAL_C_INCLUDES += frameworks/rs/cpp
LOCAL_C_INCLUDES += frameworks/rs
LOCAL_C_INCLUDES += $(intermediates)

LOCAL_CLANG := true
