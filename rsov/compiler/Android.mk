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

#=====================================================================
# Device executable bcc_rsov
#=====================================================================

include $(CLEAR_VARS)
include $(CLEAR_TBLGEN_VARS)

LOCAL_MODULE:= bcc_rsov
LOCAL_MULTILIB := first
LOCAL_MODULE_CLASS := EXECUTABLES
LOCAL_SRC_FILES := bcc_rsov.sh

include $(BUILD_PREBUILT)

#=====================================================================
# Include Subdirectories
#=====================================================================

include $(call all-makefiles-under,$(LOCAL_PATH))

