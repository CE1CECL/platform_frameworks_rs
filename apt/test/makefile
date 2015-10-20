#
# Copyright (C) 2010 The Android Open Source Project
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

RSAPT_JAR := ../../../../out/host/linux-x86/framework/rsapt.jar
ANDROID_CLASSES := ../../../../out/target/common/obj/JAVA_LIBRARIES/framework_intermediates/classes
TEST_SRC_FILES := $(shell find src -name *.java)

test.jar: $(TEST_SRC_FILES)
	mkdir -p classes   
	javac -d classes -classpath $(ANDROID_CLASSES):$(RSAPT_JAR) -sourcepath src $(TEST_SRC_FILES)
	jar cf $@ -C classes mypackage 

clean:
	$(RM) -rf  classes test.jar


