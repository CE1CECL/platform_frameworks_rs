#
# Copyright (C) 2015 The Android Open Source Project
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

# TODO Once Yang's patches to API generator land, fix version number
# appropriately.

header:
summary: Allocation Creation Functions
description:
 The functions below can be used to create allocations from a script.

 These functions can be called directly or indirectly from an invokable
 function.  If some control-flow path can result in a call to these functions
 from a RenderScript kernel function, a compiler error will be generated.
end:

function: rsCreatePrimitiveAllocation
version: 24
ret: rs_allocation
arg: rs_data_type data_type, "Data type of the allocation."
arg: uint32_t x, "Size of the allocation along the X dimension."
summary: Create an allocation of given type
description:
 Create an allocation with elements of a primitive type, as
 specified by data_type.

 Use the x, y, and z variant to create a three-dimensional allocation.
 Likewise, use the x, y variant for a two-dimensional allocation and the
 x-only variant for a single-dimensional allocaion.

test: none
end:

function: rsCreatePrimitiveAllocation
version: 24
ret: rs_allocation
arg: rs_data_type data_type
arg: uint32_t x
arg: uint32_t y, "Size of the allocation along the Y dimension."
test: none
end:

function: rsCreatePrimitiveAllocation
version: 24
ret: rs_allocation
arg: rs_data_type data_type
arg: uint32_t x
arg: uint32_t y
arg: uint32_t z, "Size of the allocation along the Z dimension."
test: none
end:

function: rsCreateVectorAllocation
version: 24
ret: rs_allocation
arg: rs_data_type data_type, "Data type of the vector element."
arg: uint32_t vector_width, "Width of the vector element."
arg: uint32_t x, "Size of the allocation along the Y dimension."
summary: Create a vector allocation of given type
description:
 Create an allocation with  elements of a vector type as specified by data_type
 and vector_width.

 Use the x, y, and z variant to create a three-dimensional allocation.
 Likewise, use the x, y variant for a two-dimensional allocation and the
 x-only variant for a single-dimensional allocaion.

test: none
end:

function: rsCreateVectorAllocation
version: 24
ret: rs_allocation
arg: rs_data_type data_type
arg: uint32_t vector_width
arg: uint32_t x
arg: uint32_t y, "Size of the allocation along the Y dimension."
test: none
end:

function: rsCreateVectorAllocation
version: 24
ret: rs_allocation
arg: rs_data_type data_type
arg: uint32_t vector_width
arg: uint32_t x
arg: uint32_t y
arg: uint32_t z, "Size of the allocation along the Y dimension."
test: none
end:
