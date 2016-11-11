/*
 * Copyright (C) 2016 The Android Open Source Project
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

#ifndef RSOV_ALLOCATION_H
#define RSOV_ALLOCATION_H

#include <vulkan/vulkan.h>

#include "rsDefines.h"

namespace android {
namespace renderscript {

class Allocation;
class Context;
class Type;

namespace rsov {

class RSoVContext;

class RSoVAllocation {
 public:
  RSoVAllocation(RSoVContext* context, const Type& type);
  ~RSoVAllocation();

  const Type& getType() const { return mType; }
  const VkDescriptorImageInfo* getImageInfo() const { return &mImageInfo; }
  char* getHostPtr() const { return mPtr; }

 private:
  void InitImage();

  char* mPtr;  // Host pointer to mmapped device memory for the Allocation
  RSoVContext* mRSoV;
  VkDevice mDevice;
  // TODO: consider not using ref
  const Type& mType;

  VkFormat mFormat;
  VkDescriptorImageInfo mImageInfo;
  VkDeviceMemory mMem;
  VkImage mImage;
  VkImageView mImageView;
  VkImageLayout mImageLayout;

  // TODO: add an underneath buffer too
};

}  // namespace rsov
}  // namespace renderscript
}  // namespace android

extern bool rsovAllocationInit(const android::renderscript::Context* rsc,
                               android::renderscript::Allocation* alloc,
                               bool forceZero);

extern void rsovAllocationDestroy(const android::renderscript::Context* rsc,
                                  android::renderscript::Allocation* alloc);

#endif  // RSOV_ALLOCATION_H
