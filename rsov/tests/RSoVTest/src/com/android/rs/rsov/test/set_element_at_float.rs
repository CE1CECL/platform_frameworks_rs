/*
 * Copyright (C) 2017 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#pragma version(1)

#pragma rs java_package_name(com.android.rs.rsov.test)

//static const int kWidth = 96;
rs_allocation g;

void RS_KERNEL test_set_element(float val, int x) {
  return rsSetElementAt_float(g, val, x);
}

void RS_KERNEL test_set_element_2D(float val, int x, int y) {
  return rsSetElementAt_float(g, val, x, y);
}

void RS_KERNEL test_set_element_3D(float val, int x, int y, int z) {
  return rsSetElementAt_float(g, val, x, y, z);
}
