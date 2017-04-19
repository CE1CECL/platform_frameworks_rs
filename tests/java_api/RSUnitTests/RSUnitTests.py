# Copyright 2017, The Android Open Source Project
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.


"""Generates necessary files for unit test versions for testing.

After adding/changing RenderScript unit tests, run `python RSUnitTests.py`
to ensure that forward/backward compatibility tests run properly.

This file is so when updating/adding unit tests there is one central location
for managing the list of unit tests and their versions.

This is necessary since forward compatibility unit tests are chosen at compile
time where backward compatibility tests are chosen at runtime.

Generates a Java file for backward compatibility testing.
Generates an Android.mk file for forward compatibility testing.
"""


import sys
import os


# List of unit tests and the API version they correspond to.
# Each test should be associated with two files:
# UT_{}.java and {}.rs
UNIT_TESTS = [
    ('alloc', 0),
    ('array_alloc', 0),
    ('array_init', 0),
    ('atomic', 0),
    ('bitfield', 0),
    ('bug_char', 0),
    ('check_dims', 0),
    ('clamp', 0),
    ('clamp_relaxed', 0),
    ('constant', 0),
    ('convert', 0),
    ('convert_relaxed', 0),
    ('copy_test', 0),
    ('element', 0),
    ('foreach', 0),
    ('foreach_bounds', 0),
    ('foreach_multi', 0),
    ('fp_mad', 0),
    ('int4', 0),
    ('kernel', 0),
    ('kernel_struct', 0),
    ('math_agree', 0),
    ('math_conformance', 0),
    ('math', 0),
    ('min', 0),
    ('noroot', 0),
    ('primitives', 0),
    ('refcount', 0),
    ('rsdebug', 0),
    ('rstime', 0),
    ('rstypes', 0),
    ('sampler', 0),
    ('static_globals', 0),
    ('struct_field_simple', 0),
    ('struct', 0),
    ('unsigned', 0),
    ('vector', 0),

    ('ctxt_default', 23),
    ('kernel2d', 23),
    ('kernel2d_oldstyle', 23),
    ('kernel3d', 23),
    ('rsdebug_23', 23),
    ('script_group2_gatherscatter', 23),
    ('script_group2_nochain', 23),
    ('script_group2_pointwise', 23),

    ('fp16', 24),
    ('fp16_globals', 24),
    ('math_24', 24),
    ('math_fp16', 24),
    ('reduce', 24),
    ('reduce_backward', 24),
    ('rsdebug_24', 24),
    ('script_group2_float', 24),
    ('single_source_alloc', 24),
    ('single_source_ref_count', 24),
    ('single_source_script', 24),
    ('small_struct', 24),
    ('small_struct_2', 24),

    ('struct_field', 26),
]


# Dictionary mapping unit tests to the corresponding needed .rs files.
# Only needed if UT_*.java does not map to *.rs.
UNIT_TEST_RS_FILES_OVERRIDE = {
    'script_group2_float': ['float_test.rs'],
    'script_group2_gatherscatter': ['addup.rs'],
    'script_group2_nochain': ['increment.rs', 'increment2.rs', 'double.rs'],
    'script_group2_pointwise': ['increment.rs', 'double.rs'],
}


# List of API versions and the corresponding build tools release version
BUILD_TOOL_VERSIONS = {
    # TODO(aeubanks): add 19 back in when
    # RS_KERNEL and target api stuff is resolved.
    #19: '19.1.0',
    21: '21.1.2',
    22: '22.0.1',
    23: '23.0.3',
    24: '24.0.3',
    25: '25.0.2',
}


def ThisScriptDir():
  """Returns the directory this script is in."""
  return os.path.dirname(os.path.realpath(__file__))


def TestsPerVersion():
  """Returns a dictionary of API versions mapped to a list of test names."""
  tests_per_version = {}
  for test, version in UNIT_TESTS:
    if version not in tests_per_version:
      tests_per_version[version] = []
    tests_per_version[version].append(test)
  return tests_per_version


def WriteMakeCopyright(gen_file):
  """Writes the copyright for a Makefile to a file."""
  gen_file.write(
      '#\n'
      '# Copyright (C) 2017 The Android Open Source Project\n'
      '#\n'
      '# Licensed under the Apache License, Version 2.0 (the "License");\n'
      '# you may not use this file except in compliance with the License.\n'
      '# You may obtain a copy of the License at\n'
      '#\n'
      '#      http://www.apache.org/licenses/LICENSE-2.0\n'
      '#\n'
      '# Unless required by applicable law or agreed to in writing, software\n'
      '# distributed under the License is distributed on an "AS IS" BASIS,\n'
      '# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.\n'
      '# See the License for the specific language governing permissions and\n'
      '# limitations under the License.\n'
      '#\n\n'
  )


def ForwardMakefileLocation():
  """Returns the location of the Makefile for forward compatibility testing."""
  return os.path.join(ThisScriptDir(), '..', 'RSTestForward', 'Android.mk')


def RSFilesForUnitTest(test):
  """Returns a list of .rs files associated with a test."""
  if test in UNIT_TEST_RS_FILES_OVERRIDE:
    return UNIT_TEST_RS_FILES_OVERRIDE[test]
  else:
    return ['{}.rs'.format(test)]


def WriteForwardMakefile(gen_file):
  """Write the Makefile for forward compatibility testing.

  Makefile contains a build target per build tool version
  for forward compatibility testing based on the unit test list at the
  top of this file."""
  WriteMakeCopyright(gen_file)
  gen_file.write(
      '# This file is auto-generated by frameworks/rs/tests/java_api/RSUnitTests/RSUnitTests.py.\n'
      '# To change unit tests version, please run the Python script above.\n\n'
      'LOCAL_PATH := $(call my-dir)\n'
  )
  tests_per_version = TestsPerVersion()
  for version in sorted(BUILD_TOOL_VERSIONS.keys()):
    tests = [test for test, test_version in UNIT_TESTS if version >= test_version]
    tests = sorted(tests)
    build_tool_version = BUILD_TOOL_VERSIONS[version]
    gen_file.write(
        '\n'
        '# RSTestForward for build tool version {}\n\n'
        'include $(CLEAR_VARS)\n\n'
        'LOCAL_MODULE_TAGS := tests\n'
        'LOCAL_STATIC_JAVA_LIBRARIES := android-support-test\n'
        'LOCAL_COMPATIBILITY_SUITE := device-tests\n'
        'LOCAL_RENDERSCRIPT_TARGET_API := 0\n'
        'LOCAL_RENDERSCRIPT_COMPATIBILITY := 19\n'
        'LOCAL_PACKAGE_NAME := RSTestForward_{}\n'
        'my_rs_path := $(TOP)/prebuilts/renderscript/host/linux-x86/{}\n'
        'LOCAL_RENDERSCRIPT_CC := $(my_rs_path)/bin/llvm-rs-cc\n'
        'LOCAL_RENDERSCRIPT_INCLUDES_OVERRIDE := $(my_rs_path)/include $(my_rs_path)/clang-include\n'
        'my_rs_path :=\n'.format(
            build_tool_version, build_tool_version, build_tool_version
        )
    )
    gen_file.write(
        'LOCAL_SRC_FILES := $(call all-java-files-under,src)\\\n'
        '    ../RSUnitTests/src/com/android/rs/unittest/UnitTest.java\\\n'
    )
    for test in tests:
      gen_file.write(
          '    ../RSUnitTests/src/com/android/rs/unittest/UT_{}.java\\\n'
          .format(test)
      )
      for rs_file in RSFilesForUnitTest(test):
        gen_file.write(
            '    ../RSUnitTests/src/com/android/rs/unittest/{}\\\n'.format(
                rs_file
            )
        )
    gen_file.write(
        '\n'
        'include $(BUILD_PACKAGE)\n'
        '$(call dist-for-goals,RSTestForward,$(LOCAL_BUILT_MODULE):$(LOCAL_PACKAGE_NAME).apk)\n'
    )


def GenerateForward():
  """Generate the necessary file for forward compatibility testing."""
  with open(ForwardMakefileLocation(), 'w') as gen_file:
    WriteForwardMakefile(gen_file)


def BackwardJavaFileLocation():
  """Returns the location of Java file for backward compatibility testing."""
  return os.path.join(ThisScriptDir(), '..', 'RSTestBackward', 'src', 'com',
                      'android', 'rs', 'testbackward', 'RSTests.java')


def WriteJavaCopyright(gen_file):
  """Writes the copyright for a Java file to a file."""
  gen_file.write(
      '/*\n'
      ' * Copyright (C) 2017 The Android Open Source Project\n'
      ' *\n'
      ' * Licensed under the Apache License, Version 2.0 (the "License");\n'
      ' * you may not use this file except in compliance with the License.\n'
      ' * You may obtain a copy of the License at\n'
      ' *\n'
      ' *      http://www.apache.org/licenses/LICENSE-2.0\n'
      ' *\n'
      ' * Unless required by applicable law or agreed to in writing, software\n'
      ' * distributed under the License is distributed on an "AS IS" BASIS,\n'
      ' * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.\n'
      ' * See the License for the specific language governing permissions and\n'
      ' * limitations under the License.\n'
      ' */\n\n'
  )


def WriteBackwardJavaFile(gen_file):
  """Write the Java file for backward compatibility testing.

  Java file determines unit tests for backward compatibility
  testing based on the unit test list at the top of this file."""
  WriteJavaCopyright(gen_file)
  gen_file.write(
      'package com.android.rs.testbackward;\n'
      '\n'
      'import com.android.rs.unittest.*;\n'
      '\n'
      'import java.util.ArrayList;\n'
      '\n'
      '/**\n'
      ' * This class is auto-generated by frameworks/rs/tests/java_api/RSUnitTests/RSUnitTests.py.\n'
      ' * To change unit tests version, please run the Python script above.\n'
      ' */\n'
      'public class RSTests {\n'
      '    public static Iterable<Class<? extends UnitTest>> getTestClassesForCurrentAPIVersion() {\n'
      '        int thisApiVersion = android.os.Build.VERSION.SDK_INT;\n'
      '\n'
      '        ArrayList<Class<? extends UnitTest>> validClasses = new ArrayList<>();'
  )
  tests_per_version = TestsPerVersion()
  for version in sorted(tests_per_version.keys()):
    tests = sorted(tests_per_version[version])
    gen_file.write(
        '\n\n        if (thisApiVersion >= {}) {{\n'.format(version)
    )
    for test in tests:
      gen_file.write(
          '            validClasses.add(UT_{}.class);\n'.format(test)
      )
    gen_file.write('        }')
  gen_file.write('\n\n        return validClasses;\n    }\n}\n')


def GenerateBackward():
  """Generate the necessary file for backward compatibility testing."""
  with open(BackwardJavaFileLocation(), 'w') as gen_file:
    WriteBackwardJavaFile(gen_file)


def DisplayHelp():
  """Print help message."""
  print 'Usage: {} [forward] [backward] [help/-h/--help]'.format(sys.argv[0])


def main():
  """Parse sys.argv and do stuff."""
  display_help = False
  error = False
  actions = []

  for arg in sys.argv[1:]:
    if arg in ('help', '-h', '--help'):
      display_help = True
    elif arg == 'backward':
      actions.append(GenerateBackward)
    elif arg == 'forward':
      actions.append(GenerateForward)
    else:
      print >> sys.stderr, 'unrecognized arg: {}'.format(arg)
      error = True

  if not error:
    if display_help:
      DisplayHelp()
    elif actions:
      for action in actions:
        action()
    else:
      # No args - do default action.
      GenerateBackward()


if __name__ == '__main__':
  main()

