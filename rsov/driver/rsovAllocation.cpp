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

#include "rsovAllocation.h"

#include <map>

#include "rsAllocation.h"
#include "rsContext.h"
#include "rsElement.h"
#include "rsType.h"
#include "rsdAllocation.h"
#include "rsovContext.h"
#include "rsovCore.h"

namespace android {
namespace renderscript {
namespace rsov {

namespace {

using std::make_pair;

// TODO: handle 8-bit, 16-bit, and 64-bit integers and floating point numbers
const std::map<std::pair<RsDataType, uint32_t>, VkFormat> mapElementToFormat {
  make_pair(make_pair(RS_TYPE_FLOAT_32, 1), VK_FORMAT_R32_SFLOAT),
    make_pair(make_pair(RS_TYPE_FLOAT_32, 2), VK_FORMAT_R32G32_SFLOAT),
    make_pair(make_pair(RS_TYPE_FLOAT_32, 3), VK_FORMAT_R32G32B32_SFLOAT),
    make_pair(make_pair(RS_TYPE_FLOAT_32, 4), VK_FORMAT_R32G32B32A32_SFLOAT),

    make_pair(make_pair(RS_TYPE_SIGNED_32, 1), VK_FORMAT_R32_SINT),
    make_pair(make_pair(RS_TYPE_SIGNED_32, 2), VK_FORMAT_R32G32_SINT),
    make_pair(make_pair(RS_TYPE_SIGNED_32, 3), VK_FORMAT_R32G32B32_SINT),
    make_pair(make_pair(RS_TYPE_SIGNED_32, 4), VK_FORMAT_R32G32B32A32_SINT),

    make_pair(make_pair(RS_TYPE_UNSIGNED_32, 1), VK_FORMAT_R32_UINT),
    make_pair(make_pair(RS_TYPE_UNSIGNED_32, 2), VK_FORMAT_R32G32_UINT),
    make_pair(make_pair(RS_TYPE_UNSIGNED_32, 3), VK_FORMAT_R32G32B32_UINT),
    make_pair(make_pair(RS_TYPE_UNSIGNED_32, 4), VK_FORMAT_R32G32B32A32_UINT),
};

VkFormat VkFormatFromRSElement(const Element& elem) {
  // TODO: reject struct, allocation, and other non-numeric element
  rsAssert(!elem.getFieldCount());

  RsDataType dataType = elem.getType();
  uint32_t vectorWidth = elem.getVectorSize();

  auto it = mapElementToFormat.find(make_pair(dataType, vectorWidth));
  if (it != mapElementToFormat.end()) {
    return it->second;
  }

  rsAssert(0);

  return VK_FORMAT_R32G32B32A32_SFLOAT;
}

}

RSoVAllocation::RSoVAllocation(RSoVContext* context, const Type& type) :
  mRSoV(context), mDevice(context->getDevice()), mType(type) {
  InitImage();
}

RSoVAllocation::~RSoVAllocation() {
  vkDestroyImageView(mDevice, mImageView, nullptr);
  vkDestroyImage(mDevice, mImage, nullptr);
  vkFreeMemory(mDevice, mMem, nullptr);
}

void RSoVAllocation::InitImage() {
    VkResult res;

    mFormat = VkFormatFromRSElement(*mType.getElement());

    const uint32_t width  = mType.getDimX();
    const uint32_t height = mType.getDimY();
    // uint32_t depth  = mType.getDimZ();
    const uint32_t depth = 1;

    VkImageCreateInfo createInfo = {
      .sType                 = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
      .pNext                 = nullptr,
      .flags                 = 0,
      .imageType             = VK_IMAGE_TYPE_2D,
      .format                = mFormat,
      .extent                = { width, height,depth },
      .mipLevels             = 1,
      .arrayLayers           = 1,
      .samples               = VK_SAMPLE_COUNT_1_BIT,
      .tiling                = VK_IMAGE_TILING_LINEAR,
      .usage                 = VK_IMAGE_USAGE_STORAGE_BIT,
      .sharingMode           = VK_SHARING_MODE_EXCLUSIVE,
      .queueFamilyIndexCount = 0,
      .pQueueFamilyIndices   = nullptr,
      .initialLayout         = VK_IMAGE_LAYOUT_PREINITIALIZED,
    };

    res = vkCreateImage(mDevice, &createInfo, nullptr, &mImage);
    rsAssert(res == VK_SUCCESS);

    VkMemoryRequirements mem_reqs;
    vkGetImageMemoryRequirements(mDevice, mImage, &mem_reqs);

    ALOGI("size of memory needed  = %u", (uint)mem_reqs.size);

    VkMemoryAllocateInfo allocateInfo = {
      .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
      .pNext = nullptr,
      .allocationSize = mem_reqs.size,
    };

    /* Use the memory properties to determine the type of memory required */
    bool pass;
    pass = mRSoV->MemoryTypeFromProperties(mem_reqs.memoryTypeBits,
                                           VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                                           VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                                           &allocateInfo.memoryTypeIndex);
    ALOGI("TypeBits = 0x%08X", mem_reqs.memoryTypeBits);
    rsAssert(pass);

    // TODO: Make this aligned
    res = vkAllocateMemory(mDevice, &allocateInfo, nullptr, &mMem);
    rsAssert(res == VK_SUCCESS);

    res = vkBindImageMemory(mDevice, mImage, mMem, 0);
    rsAssert(res == VK_SUCCESS);

    VkImageViewCreateInfo view_info = {
      .sType            = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
      .pNext            = nullptr,
      .image            = mImage,
      .viewType         = VK_IMAGE_VIEW_TYPE_2D,
      .format           = mFormat,
      .components       = {
        .r = VK_COMPONENT_SWIZZLE_IDENTITY,
        .g = VK_COMPONENT_SWIZZLE_IDENTITY,
        .b = VK_COMPONENT_SWIZZLE_IDENTITY,
        .a = VK_COMPONENT_SWIZZLE_IDENTITY,
      },
      .subresourceRange = {
        .aspectMask     = VK_IMAGE_ASPECT_COLOR_BIT,
        .baseMipLevel   = 0,
        .levelCount     = 1,
        .baseArrayLayer = 0,
        .layerCount     = 1,
      },
    };

    res = vkCreateImageView(mDevice, &view_info, nullptr, &mImageView);
    rsAssert(res == VK_SUCCESS);

    mImageLayout = VK_IMAGE_LAYOUT_GENERAL;

    mImageInfo = {
      .imageView   = mImageView,
      .imageLayout = mImageLayout,
    };

    res = vkMapMemory(mDevice, mMem, 0, mem_reqs.size, 0, (void**) &mPtr);
    rsAssert(res == VK_SUCCESS);
}

}  // namespace rsov
}  // namespace renderscript
}  // namespace android

using namespace android::renderscript;
using namespace android::renderscript::rsov;

bool rsovAllocationInit(const android::renderscript::Context *rsc,
                        android::renderscript::Allocation *alloc,
                        bool forceZero) {
  RSoVHal* hal = static_cast<RSoVHal*>(rsc->mHal.drv);
  RSoVContext* rsov = hal->mRSoV;
  const Type* type = alloc->getType();

  RSoVAllocation* rsovAlloc = new RSoVAllocation(rsov, *type);
  alloc->mHal.drv = rsovAlloc;
  AllocationBuildPointerTable(rsc, alloc, type, (uint8_t*)rsovAlloc->getHostPtr());
  return true;
}

void rsovAllocationDestroy(const Context *rsc, Allocation *alloc) {
  RSoVAllocation* rsovAlloc = static_cast<RSoVAllocation*>(alloc->mHal.drv);
  delete rsovAlloc;
  alloc->mHal.drv = nullptr;
}
