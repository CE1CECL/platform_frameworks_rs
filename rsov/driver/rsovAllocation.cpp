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

#include <android/native_window.h>
#include <string.h>

#include "rsAllocation.h"
#include "rsContext.h"
#include "rsCppUtils.h"
#include "rsElement.h"
#include "rsType.h"
#include "rsovContext.h"
#include "rsovCore.h"

namespace android {
namespace renderscript {
namespace rsov {

namespace {

// TODO: Handle 16-bit, and 64-bit integers and floating point numbers
const std::map<std::pair<RsDataType, uint32_t>, VkFormat> mapElementToFormat{
  std::make_pair(std::make_pair(RS_TYPE_FLOAT_32, 1), VK_FORMAT_R32_SFLOAT),
  std::make_pair(std::make_pair(RS_TYPE_FLOAT_32, 2), VK_FORMAT_R32G32_SFLOAT),
  std::make_pair(std::make_pair(RS_TYPE_FLOAT_32, 3), VK_FORMAT_R32G32B32_SFLOAT),
  std::make_pair(std::make_pair(RS_TYPE_FLOAT_32, 4), VK_FORMAT_R32G32B32A32_SFLOAT),

  std::make_pair(std::make_pair(RS_TYPE_SIGNED_32, 1), VK_FORMAT_R32_SINT),
  std::make_pair(std::make_pair(RS_TYPE_SIGNED_32, 2), VK_FORMAT_R32G32_SINT),
  std::make_pair(std::make_pair(RS_TYPE_SIGNED_32, 3), VK_FORMAT_R32G32B32_SINT),
  std::make_pair(std::make_pair(RS_TYPE_SIGNED_32, 4), VK_FORMAT_R32G32B32A32_SINT),

  std::make_pair(std::make_pair(RS_TYPE_UNSIGNED_32, 1), VK_FORMAT_R32_UINT),
  std::make_pair(std::make_pair(RS_TYPE_UNSIGNED_32, 2), VK_FORMAT_R32G32_UINT),
  std::make_pair(std::make_pair(RS_TYPE_UNSIGNED_32, 3), VK_FORMAT_R32G32B32_UINT),
  std::make_pair(std::make_pair(RS_TYPE_UNSIGNED_32, 4), VK_FORMAT_R32G32B32A32_UINT),

  std::make_pair(std::make_pair(RS_TYPE_UNSIGNED_8, 1), VK_FORMAT_R32_UINT),
  std::make_pair(std::make_pair(RS_TYPE_UNSIGNED_8, 2), VK_FORMAT_R32G32_UINT),
  std::make_pair(std::make_pair(RS_TYPE_UNSIGNED_8, 3), VK_FORMAT_R32G32B32_UINT),
  std::make_pair(std::make_pair(RS_TYPE_UNSIGNED_8, 4), VK_FORMAT_R32G32B32A32_UINT),
};

VkFormat VkFormatFromRSElement(const Element &elem) {
  // Only expect element type to be non-aggregate types.
  rsAssert(!elem.getFieldCount());

  RsDataType dataType = elem.getType();
  uint32_t vectorWidth = elem.getVectorSize();

  auto it = mapElementToFormat.find(std::make_pair(dataType, vectorWidth));
  if (it != mapElementToFormat.end()) {
    return it->second;
  }

  rsAssert(0 && "Unexpected RS Element to map to VkFormat");

  return VK_FORMAT_R32G32B32A32_SFLOAT;
}

size_t DeriveYUVLayout(int yuv, Allocation::Hal::DrvState *state) {
  // For the flexible YCbCr format, layout is initialized during call to
  // Allocation::ioReceive.  Return early and avoid clobberring any
  // pre-existing layout.
  if (yuv == HAL_PIXEL_FORMAT_YCbCr_420_888) {
    return 0;
  }

  // YUV only supports basic 2d
  // so we can stash the plane pointers in the mipmap levels.
  size_t uvSize = 0;
  state->lod[1].dimX = state->lod[0].dimX / 2;
  state->lod[1].dimY = state->lod[0].dimY / 2;
  state->lod[2].dimX = state->lod[0].dimX / 2;
  state->lod[2].dimY = state->lod[0].dimY / 2;
  state->yuv.shift = 1;
  state->yuv.step = 1;
  state->lodCount = 3;

  switch (yuv) {
    case HAL_PIXEL_FORMAT_YV12:
      state->lod[2].stride = rsRound(state->lod[0].stride >> 1, 16);
      state->lod[2].mallocPtr = ((uint8_t *)state->lod[0].mallocPtr) +
                                (state->lod[0].stride * state->lod[0].dimY);
      uvSize += state->lod[2].stride * state->lod[2].dimY;

      state->lod[1].stride = state->lod[2].stride;
      state->lod[1].mallocPtr = ((uint8_t *)state->lod[2].mallocPtr) +
                                (state->lod[2].stride * state->lod[2].dimY);
      uvSize += state->lod[1].stride * state->lod[2].dimY;
      break;
    case HAL_PIXEL_FORMAT_YCrCb_420_SP:  // NV21
      // state->lod[1].dimX = state->lod[0].dimX;
      state->lod[1].stride = state->lod[0].stride;
      state->lod[2].stride = state->lod[0].stride;
      state->lod[2].mallocPtr = ((uint8_t *)state->lod[0].mallocPtr) +
                                (state->lod[0].stride * state->lod[0].dimY);
      state->lod[1].mallocPtr = ((uint8_t *)state->lod[2].mallocPtr) + 1;
      uvSize += state->lod[1].stride * state->lod[1].dimY;
      state->yuv.step = 2;
      break;
    default:
      rsAssert(0);
  }

  return uvSize;
}

// TODO: Dedup this with the same code under frameworks/rs/driver
size_t AllocationBuildPointerTable(const Context *rsc, const Allocation *alloc,
                                   const Type *type, uint8_t *ptr,
                                   size_t requiredAlignment) {
  alloc->mHal.drvState.lod[0].dimX = type->getDimX();
  alloc->mHal.drvState.lod[0].dimY = type->getDimY();
  alloc->mHal.drvState.lod[0].dimZ = type->getDimZ();
  alloc->mHal.drvState.lod[0].mallocPtr = 0;
  // Stride needs to be aligned to a boundary defined by requiredAlignment!
  size_t stride =
      alloc->mHal.drvState.lod[0].dimX * type->getElementSizeBytes();
  alloc->mHal.drvState.lod[0].stride = rsRound(stride, requiredAlignment);
  alloc->mHal.drvState.lodCount = type->getLODCount();
  alloc->mHal.drvState.faceCount = type->getDimFaces();

  size_t offsets[Allocation::MAX_LOD];
  memset(offsets, 0, sizeof(offsets));

  size_t o = alloc->mHal.drvState.lod[0].stride *
             rsMax(alloc->mHal.drvState.lod[0].dimY, 1u) *
             rsMax(alloc->mHal.drvState.lod[0].dimZ, 1u);
  if (alloc->mHal.state.yuv) {
    o += DeriveYUVLayout(alloc->mHal.state.yuv, &alloc->mHal.drvState);

    for (uint32_t ct = 1; ct < alloc->mHal.drvState.lodCount; ct++) {
      offsets[ct] = (size_t)alloc->mHal.drvState.lod[ct].mallocPtr;
    }
  } else if (alloc->mHal.drvState.lodCount > 1) {
    uint32_t tx = alloc->mHal.drvState.lod[0].dimX;
    uint32_t ty = alloc->mHal.drvState.lod[0].dimY;
    uint32_t tz = alloc->mHal.drvState.lod[0].dimZ;
    for (uint32_t lod = 1; lod < alloc->mHal.drvState.lodCount; lod++) {
      alloc->mHal.drvState.lod[lod].dimX = tx;
      alloc->mHal.drvState.lod[lod].dimY = ty;
      alloc->mHal.drvState.lod[lod].dimZ = tz;
      alloc->mHal.drvState.lod[lod].stride =
          rsRound(tx * type->getElementSizeBytes(), requiredAlignment);
      offsets[lod] = o;
      o += alloc->mHal.drvState.lod[lod].stride * rsMax(ty, 1u) * rsMax(tz, 1u);
      if (tx > 1) tx >>= 1;
      if (ty > 1) ty >>= 1;
      if (tz > 1) tz >>= 1;
    }
  }

  alloc->mHal.drvState.faceOffset = o;

  alloc->mHal.drvState.lod[0].mallocPtr = ptr;
  for (uint32_t lod = 1; lod < alloc->mHal.drvState.lodCount; lod++) {
    alloc->mHal.drvState.lod[lod].mallocPtr = ptr + offsets[lod];
  }

  size_t allocSize = alloc->mHal.drvState.faceOffset;
  if (alloc->mHal.drvState.faceCount) {
    allocSize *= 6;
  }

  return allocSize;
}

size_t AllocationBuildPointerTable(const Context *rsc, const Allocation *alloc,
                                   const Type *type, uint8_t *ptr) {
  return AllocationBuildPointerTable(rsc, alloc, type, ptr,
                                     Allocation::kMinimumRSAlignment);
}

uint8_t *GetOffsetPtr(const Allocation *alloc, uint32_t xoff, uint32_t yoff,
                      uint32_t zoff, uint32_t lod,
                      RsAllocationCubemapFace face) {
  uint8_t *ptr = (uint8_t*)((RSoVAllocation *)alloc->mHal.drv)->getHostPtr();
  ptr += face * alloc->mHal.drvState.faceOffset;
  ptr += zoff * alloc->mHal.drvState.lod[lod].dimY *
         alloc->mHal.drvState.lod[lod].stride;
  ptr += yoff * alloc->mHal.drvState.lod[lod].stride;
  ptr += xoff * alloc->mHal.state.elementSizeBytes;
  return ptr;
}

void mip565(const Allocation *alloc, int lod, RsAllocationCubemapFace face) {
  uint32_t w = alloc->mHal.drvState.lod[lod + 1].dimX;
  uint32_t h = alloc->mHal.drvState.lod[lod + 1].dimY;

  for (uint32_t y = 0; y < h; y++) {
    uint16_t *oPtr = (uint16_t *)GetOffsetPtr(alloc, 0, y, 0, lod + 1, face);
    const uint16_t *i1 =
        (uint16_t *)GetOffsetPtr(alloc, 0, 0, y * 2, lod, face);
    const uint16_t *i2 =
        (uint16_t *)GetOffsetPtr(alloc, 0, 0, y * 2 + 1, lod, face);

    for (uint32_t x = 0; x < w; x++) {
      *oPtr = rsBoxFilter565(i1[0], i1[1], i2[0], i2[1]);
      oPtr++;
      i1 += 2;
      i2 += 2;
    }
  }
}

void mip8888(const Allocation *alloc, int lod, RsAllocationCubemapFace face) {
  uint32_t w = alloc->mHal.drvState.lod[lod + 1].dimX;
  uint32_t h = alloc->mHal.drvState.lod[lod + 1].dimY;

  for (uint32_t y = 0; y < h; y++) {
    uint32_t *oPtr = (uint32_t *)GetOffsetPtr(alloc, 0, y, 0, lod + 1, face);
    const uint32_t *i1 =
        (uint32_t *)GetOffsetPtr(alloc, 0, y * 2, 0, lod, face);
    const uint32_t *i2 =
        (uint32_t *)GetOffsetPtr(alloc, 0, y * 2 + 1, 0, lod, face);

    for (uint32_t x = 0; x < w; x++) {
      *oPtr = rsBoxFilter8888(i1[0], i1[1], i2[0], i2[1]);
      oPtr++;
      i1 += 2;
      i2 += 2;
    }
  }
}

void mip8(const Allocation *alloc, int lod, RsAllocationCubemapFace face) {
  uint32_t w = alloc->mHal.drvState.lod[lod + 1].dimX;
  uint32_t h = alloc->mHal.drvState.lod[lod + 1].dimY;

  for (uint32_t y = 0; y < h; y++) {
    uint8_t *oPtr = GetOffsetPtr(alloc, 0, y, 0, lod + 1, face);
    const uint8_t *i1 = GetOffsetPtr(alloc, 0, y * 2, 0, lod, face);
    const uint8_t *i2 = GetOffsetPtr(alloc, 0, y * 2 + 1, 0, lod, face);

    for (uint32_t x = 0; x < w; x++) {
      *oPtr = (uint8_t)(((uint32_t)i1[0] + i1[1] + i2[0] + i2[1]) * 0.25f);
      oPtr++;
      i1 += 2;
      i2 += 2;
    }
  }
}

}  // anonymous namespace

RSoVAllocation::RSoVAllocation(RSoVContext *context, const Type *type,
                               size_t bufferSize)
    : mRSoV(context), mBuffer(new RSoVBuffer(context, bufferSize, false)),
#ifdef USE_DEVICE_LOCAL_MEMORY
      mBufferDeviceLocal(new RSoVBuffer(context, bufferSize, true)),
#endif
#ifdef USE_IMAGE
      mImage(RSoVImage::Create(context, *type)),
#endif
      mType(type),
      mBackedByImage(false),
      mWidth(type->getDimX()),
      mHeight(type->getDimY()),
      mDepth(type->getDimZ()) {}

RSoVBuffer::RSoVBuffer(RSoVContext *context, size_t size, bool device_local)
    : mRSoV(context), mDevice(context->getDevice()) {
  InitBuffer(size, device_local);
}

RSoVBuffer::~RSoVBuffer() {
  vkUnmapMemory(mDevice, mMem);
  vkDestroyBuffer(mDevice, mBuf, nullptr);
  vkFreeMemory(mDevice, mMem, nullptr);
}

void RSoVBuffer::InitBuffer(size_t bufferSize, bool device_local) {
  VkResult res;

  VkBufferCreateInfo buf_info = {
      .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
      .pNext = nullptr,
      .usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT |
               VK_BUFFER_USAGE_TRANSFER_SRC_BIT |
               VK_BUFFER_USAGE_TRANSFER_DST_BIT,
      .size = bufferSize,
      .queueFamilyIndexCount = 0,
      .pQueueFamilyIndices = nullptr,
      .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
      .flags = 0,
  };
  res = vkCreateBuffer(mDevice, &buf_info, nullptr, &mBuf);
  rsAssert(res == VK_SUCCESS);

  VkMemoryRequirements mem_reqs;
  vkGetBufferMemoryRequirements(mDevice, mBuf, &mem_reqs);

  VkMemoryAllocateInfo allocateInfo = {
      .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
      .pNext = nullptr,
      .memoryTypeIndex = 0,
      .allocationSize = mem_reqs.size,
  };

  const uint32_t requiredBits = device_local?
    VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT :
    VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
    VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

  bool foundProperMemoryType = mRSoV->MemoryTypeFromProperties(
      mem_reqs.memoryTypeBits, requiredBits,
      &allocateInfo.memoryTypeIndex);
  rsAssert(foundProperMemoryType);

  // TODO: Make this aligned
  res = vkAllocateMemory(mDevice, &allocateInfo, nullptr, &mMem);
  rsAssert(res == VK_SUCCESS);

  res = vkBindBufferMemory(mDevice, mBuf, mMem, 0);
  rsAssert(res == VK_SUCCESS);

  mBufferInfo.buffer = mBuf;
  mBufferInfo.offset = 0;
  mBufferInfo.range = bufferSize;

  res = vkMapMemory(mDevice, mMem, 0, mem_reqs.size, 0, (void **)&mPtr);
  rsAssert(res == VK_SUCCESS);
}

RSoVImage *RSoVImage::Create(RSoVContext *context, const Type &type) {
  std::unique_ptr<RSoVImage> rsov_image(new RSoVImage());
  VkResult res;

  const Element &element = *type.getElement();
  rsov_image->mFormat = VkFormatFromRSElement(element);

  // TODO: Handle LoD, faces, and YUV.
  const uint32_t width = type.getDimX();
  const uint32_t height = type.getDimY();
  const uint32_t depth = type.getDimZ();
  const VkExtent3D extent = { width, rsMax(height, 1U), rsMax(depth, 1U) };
  rsov_image->mExtent = extent;

  VkImageType imageType;
  VkImageViewType viewType;

  if (depth < 1) {
    if (height < 1) {
      imageType = VK_IMAGE_TYPE_1D;
      viewType = VK_IMAGE_VIEW_TYPE_1D;
    } else {
      imageType = VK_IMAGE_TYPE_2D;
      viewType = VK_IMAGE_VIEW_TYPE_2D;
    }
  } else {
    imageType = VK_IMAGE_TYPE_3D;
    viewType = VK_IMAGE_VIEW_TYPE_3D;
  }

  VkImageCreateInfo createInfo = {
    .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .imageType = imageType,
    .format = rsov_image->mFormat,
    .extent = extent,
    // TODO: Add support for MIP levels
    .mipLevels = 1,
    .arrayLayers = 1,
    .samples = VK_SAMPLE_COUNT_1_BIT,
    .tiling = VK_IMAGE_TILING_LINEAR,
    .usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT,
    .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
    .queueFamilyIndexCount = 0,
    .pQueueFamilyIndices = nullptr,
    .initialLayout = VK_IMAGE_LAYOUT_GENERAL,
  };

#ifndef USE_STORAGE_IMAGE
  createInfo.usage |= VK_IMAGE_USAGE_SAMPLED_BIT;
  createInfo.usage &= ~VK_IMAGE_USAGE_STORAGE_BIT;
#else
  createInfo.usage |= VK_IMAGE_USAGE_STORAGE_BIT;
  createInfo.usage &= ~VK_IMAGE_USAGE_SAMPLED_BIT;
#endif

  VkDevice device = context->getDevice();
  res = vkCreateImage(device, &createInfo, nullptr, &rsov_image->mImage);
  if (res != VK_SUCCESS) {
    rsAssert(0 && "Failed creating image");
    return nullptr;
  }

  VkMemoryRequirements mem_reqs;
  vkGetImageMemoryRequirements(device, rsov_image->mImage, &mem_reqs);

  VkMemoryAllocateInfo allocateInfo = {
    .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
    .pNext = nullptr,
    .allocationSize = mem_reqs.size,
  };

  const bool foundRequiredMemoryType = context->MemoryTypeFromProperties(
      mem_reqs.memoryTypeBits,
#ifndef HOST_VISIBLE_IMAGE
      VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
#else
      VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
      VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
#endif
      &allocateInfo.memoryTypeIndex);

  if ( ! foundRequiredMemoryType ) {
    // TODO: destroy mImage
    rsAssert(0 && "Failed finding required memory type");
    return nullptr;
  }

  // TODO: Make this aligned
  res = vkAllocateMemory(device, &allocateInfo, nullptr,
                         &rsov_image->mMem);
  if (res != VK_SUCCESS) {
    // TODO: destroy mImage
    return nullptr;
  }

  res = vkBindImageMemory(device, rsov_image->mImage,
                          rsov_image->mMem, 0);
  if (res != VK_SUCCESS) {
    // TODO: destroy mImage
    // TODO: release memory
    rsAssert(0 && "Failed binding image memory");
    return nullptr;
  }

  VkImageViewCreateInfo view_info = {
    .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
    .pNext = nullptr,
    .image = rsov_image->mImage,
    .viewType = viewType,
    .format = rsov_image->mFormat,
    .components = {
      .r = VK_COMPONENT_SWIZZLE_IDENTITY,
      .g = VK_COMPONENT_SWIZZLE_IDENTITY,
      .b = VK_COMPONENT_SWIZZLE_IDENTITY,
      .a = VK_COMPONENT_SWIZZLE_IDENTITY,
    },
    .subresourceRange = {
      .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
      .baseMipLevel = 0,
      .levelCount = 1,
      .baseArrayLayer = 0,
      .layerCount = 1,
    },
  };

  res = vkCreateImageView(device, &view_info, nullptr, &rsov_image->mImageView);
  if (res != VK_SUCCESS) {
    rsAssert(0 && "Failed creating image view");
    return nullptr;
  }

#ifndef USE_STORAGE_IMAGE
  VkSampler sampler;
  VkSamplerCreateInfo samplerCreateInfo = {
    .sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
    .magFilter = VK_FILTER_NEAREST,
    .minFilter = VK_FILTER_NEAREST,
    .mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST,
    .addressModeU = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
    .addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
    .addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
    .mipLodBias = 0.0,
    .anisotropyEnable = VK_FALSE,
    .maxAnisotropy = 0,
    .compareEnable = VK_FALSE,
    .compareOp = VK_COMPARE_OP_NEVER,
    .minLod = 0.0,
    .maxLod = 0.0,
    .borderColor = VK_BORDER_COLOR_FLOAT_OPAQUE_WHITE,
    .unnormalizedCoordinates = VK_TRUE,
  };

  /* create sampler */
  res = vkCreateSampler(device, &samplerCreateInfo, nullptr, &sampler);
  if (res != VK_SUCCESS) {
    return nullptr;
  }

  rsov_image->mImageInfo.sampler = sampler;
#endif

  rsov_image->mImageInfo.imageView = rsov_image->mImageView;
  rsov_image->mImageInfo.imageLayout = VK_IMAGE_LAYOUT_GENERAL;

#ifdef HOST_VISIBLE_IMAGE
  // TODO: do not map. copy from the default shared buffer instead.
  res = vkMapMemory(device, rsov_image->mMem, 0, mem_reqs.size, 0,
                    (void **)&rsov_image->mPtr);
  rsAssert(res == VK_SUCCESS);
#endif

  return rsov_image.release();
}

void RSoVAllocation::setSurface(RSoVContext *rsov, ANativeWindow *nw) {
  wndSurface = nw;

  if (!nw) {
    mSwapchain.reset(nullptr);
    return;
  }

  auto *rsov_swapchain = RSoVSwapchain::Create(rsov, nw);

  if (!rsov_swapchain) {
    ALOGE("Failed to create a swapchain");
  }

  mSwapchain.reset(rsov_swapchain);
}

int RSoVAllocation::present() {
  VkResult res;

  mSwapchainImage.reset(mSwapchain->acquireImage());

  VkDevice device = mRSoV->getDevice();

  VkCommandBuffer cmd;
  VkCommandPool cmd_pool = mRSoV->getCmdPool();
  VkCommandBufferAllocateInfo cmd_info = {
      .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
      .pNext = nullptr,
      .commandPool = cmd_pool,
      .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
      .commandBufferCount = 1,
  };

  res = vkAllocateCommandBuffers(device, &cmd_info, &cmd);
  rsAssert(res == VK_SUCCESS);
  if (res != VK_SUCCESS) {
    return -1;
  }

  VkCommandBufferBeginInfo cmd_buf_info = {
      .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
      .pNext = nullptr,
      .flags = 0,
      .pInheritanceInfo = nullptr,
  };

  res = vkBeginCommandBuffer(cmd, &cmd_buf_info);
  rsAssert(res == VK_SUCCESS);
  if (res != VK_SUCCESS) {
    return -1;
  }

  // Change the swapchain image layout so that we can copy to it from a buffer
  VkImageMemoryBarrier pre_copy_barrier = {
    .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
    .pNext = nullptr,
    .oldLayout = VK_IMAGE_LAYOUT_UNDEFINED,
    .newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
    .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
    .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
    .srcAccessMask = VK_ACCESS_MEMORY_READ_BIT,
    .dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT,
    .image = mSwapchainImage->image,
    .subresourceRange = {
      .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
      .baseMipLevel = 0,
      .levelCount = 1,
      .baseArrayLayer = 0,
      .layerCount = 1,
    },
  };

  vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TRANSFER_BIT,
      VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 0, nullptr, 0, nullptr,
      1, &pre_copy_barrier);

  VkBufferImageCopy region = {
    // The offset in rsov_allocation_t where real data begins.
    // Only copy data region. Skip metadata, i.e., rsov_type_t.
    .bufferOffset = sizeof(rsov_type_t),
    .bufferRowLength = mWidth,
    .bufferImageHeight = mHeight,
    .imageSubresource = {
      .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
      .mipLevel = 0,
      .baseArrayLayer = 0,
      .layerCount = 1
    },
    .imageOffset = { 0, 0, 0 },
    .imageExtent = { mSwapchain->mExtent.width, mSwapchain->mExtent.height, 1 }
  };

  ALOGV("copying buffer to image for region: (0,0) - (%d, %d)",
        region.imageExtent.width, region.imageExtent.height);

  vkCmdCopyBufferToImage(cmd,
                         getBuffer()->getVkBuffer(),
                         mSwapchainImage->image,
                         VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                         1, &region);

  // Change the swapchain image layout back so that we can present it
  VkImageMemoryBarrier copy_to_presentation_barrier = {
    .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
    .pNext = nullptr,
    .oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
    .newLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
    .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
    .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
    .srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT,
    .dstAccessMask = VK_ACCESS_MEMORY_READ_BIT,
    .image = mSwapchainImage->image,
    .subresourceRange ={
      .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
      .baseMipLevel = 0,
      .levelCount = 1,
      .baseArrayLayer = 0,
      .layerCount = 1,
    },
  };

  vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TRANSFER_BIT,
     VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, 0, 0, nullptr, 0, nullptr,
     1, &copy_to_presentation_barrier);

  res = vkEndCommandBuffer(cmd);
  rsAssert(res == VK_SUCCESS);

#if 0
  VkSemaphore sema_ready;

  VkSemaphoreCreateInfo semaphoreCreateInfo = {
    .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
    .pNext = NULL,
    .flags = 0
  };

  res = vkCreateSemaphore(device, &semaphoreCreateInfo, NULL, &sema_ready);
  if (res != VK_SUCCESS) {
    return -1;
  }
#endif

  VkSubmitInfo submit_info = {
      .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
      .waitSemaphoreCount = 1,
      .pWaitSemaphores = &mSwapchain->mSemComplete,
#if 0
      .signalSemaphoreCount = 1,
      .pSignalSemaphores = &sema_ready,
#endif
      .commandBufferCount = 1,
      .pCommandBuffers = &cmd,
  };

  vkQueueSubmit(mSwapchain->getQueue(), 1, &submit_info, VK_NULL_HANDLE);

  VkSwapchainKHR swapchains[] = { mSwapchain->getVulkanSwapchain() };
  uint32_t indices[] = { mSwapchain->getBufferIndex(), };

  VkPresentInfoKHR present_info = {
    .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
    .pNext = NULL,
    .swapchainCount = 1,
    .pSwapchains = swapchains,
    .pImageIndices = indices,
#if 0
    .pWaitSemaphores = &sema_ready,
    .waitSemaphoreCount = 1,
#endif
    .pResults = NULL,
  };

  res = vkQueuePresentKHR(mSwapchain->getQueue(), &present_info);
  if (res != VK_SUCCESS) {
    ALOGE("vkQueuePresentKHR failed. error code=%d", res);
  }

  // vkDestroySemaphore(device, sema_ready, NULL);
  VkCommandBuffer cmd_bufs[] = {cmd};
  vkFreeCommandBuffers(device, cmd_pool, 1, cmd_bufs);

  return 0;
}

}  // namespace rsov
}  // namespace renderscript
}  // namespace android

using android::renderscript::Allocation;
using android::renderscript::Context;
using android::renderscript::Element;
using android::renderscript::Type;
using android::renderscript::rs_allocation;
using android::renderscript::rsMax;
using namespace android::renderscript::rsov;

bool rsovAllocationInit(const Context *rsc, Allocation *alloc, bool forceZero) {
  RSoVHal *hal = static_cast<RSoVHal *>(rsc->mHal.drv);
  RSoVContext *rsov = hal->mRSoV;
  const Type *type = alloc->getType();

  // Calculate the object size.
  size_t allocSize = AllocationBuildPointerTable(rsc, alloc, type, nullptr);

  // Reserve space for type metadata
  allocSize += sizeof(rsov_type_t);

  RSoVAllocation *rsovAlloc = new RSoVAllocation(rsov, type, allocSize);
  alloc->mHal.drv = rsovAlloc;
  AllocationBuildPointerTable(rsc, alloc, type,
                              (uint8_t *)rsovAlloc->getHostPtr());

  if (alloc->mHal.state.userProvidedPtr != nullptr) {
    rsovAllocationData2D(rsc, alloc, 0, 0, 0, RS_ALLOCATION_CUBEMAP_FACE_POSITIVE_X, alloc->getType()->getDimX(), alloc->getType()->getDimY(), alloc->mHal.state.userProvidedPtr, allocSize - sizeof(rsov_type_t), 0);
  }

  // Initialize type metadata, which includes Allocaiton dimenstions.
  rsov_type_t *t = rsovAlloc->getRSoVType();
  t->dim0 = type->getDimX();
  t->dim1 = type->getDimY();
  t->dim2 = type->getDimZ();

  if (t->dim1 == 0) {
    t->num_dim = 1;
  } else {
    if (t->dim2 == 0) {
      t->num_dim = 2;
    } else {
      t->num_dim = 3;
    }
  }
  t->element_size = type->getElementSizeBytes();

  return true;
}

void rsovAllocationDestroy(const Context *rsc, Allocation *alloc) {
  RSoVAllocation *drv = static_cast<RSoVAllocation *>(alloc->mHal.drv);
  delete drv;
  alloc->mHal.drv = nullptr;
}

void rsovAllocationData1D(const Context *rsc, const Allocation *alloc,
                          uint32_t xoff, uint32_t lod, size_t count,
                          const void *data, size_t sizeBytes) {
  const size_t eSize = alloc->mHal.state.type->getElementSizeBytes();
  uint8_t *ptr =
      GetOffsetPtr(alloc, xoff, 0, 0, 0, RS_ALLOCATION_CUBEMAP_FACE_POSITIVE_X);
  size_t size = count * eSize;
  if (ptr != data) {
    // Skip the copy if we are the same allocation. This can arise from
    // our Bitmap optimization, where we share the same storage.
    if (alloc->mHal.state.hasReferences) {
      alloc->incRefs(data, count);
      alloc->decRefs(ptr, count);
    }
    memcpy(ptr, data, size);
  }
}

void rsovAllocationData2D(const Context *rsc, const Allocation *alloc,
                          uint32_t xoff, uint32_t yoff, uint32_t lod,
                          RsAllocationCubemapFace face, uint32_t w, uint32_t h,
                          const void *data, size_t sizeBytes, size_t stride) {
  size_t eSize = alloc->mHal.state.elementSizeBytes;
  size_t lineSize = eSize * w;
  if (!stride) {
    stride = lineSize;
  }

  if (alloc->mHal.drvState.lod[0].mallocPtr) {
    const uint8_t *src = static_cast<const uint8_t *>(data);
    uint8_t *dst = GetOffsetPtr(alloc, xoff, yoff, 0, lod, face);

    for (uint32_t line = yoff; line < (yoff + h); line++) {
      if (alloc->mHal.state.hasReferences) {
        alloc->incRefs(src, w);
        alloc->decRefs(dst, w);
      }
      memcpy(dst, src, lineSize);
      src += stride;
      dst += alloc->mHal.drvState.lod[lod].stride;
    }
    // TODO: handle YUV Allocations
    if (alloc->mHal.state.yuv) {
      size_t clineSize = lineSize;
      int lod = 1;
      int maxLod = 2;
      if (alloc->mHal.state.yuv == HAL_PIXEL_FORMAT_YV12) {
        maxLod = 3;
        clineSize >>= 1;
      } else if (alloc->mHal.state.yuv == HAL_PIXEL_FORMAT_YCrCb_420_SP) {
        lod = 2;
        maxLod = 3;
      }

      while (lod < maxLod) {
        uint8_t *dst = GetOffsetPtr(alloc, xoff, yoff, 0, lod, face);

        for (uint32_t line = (yoff >> 1); line < ((yoff + h) >> 1); line++) {
          memcpy(dst, src, clineSize);
          // When copying from an array to an Allocation, the src pointer
          // to the array should just move by the number of bytes copied.
          src += clineSize;
          dst += alloc->mHal.drvState.lod[lod].stride;
        }
        lod++;
      }
    }
  }
}

void rsovAllocationData3D(const Context *rsc, const Allocation *alloc,
                          uint32_t xoff, uint32_t yoff, uint32_t zoff,
                          uint32_t lod, uint32_t w, uint32_t h, uint32_t d,
                          const void *data, size_t sizeBytes, size_t stride) {
  uint32_t eSize = alloc->mHal.state.elementSizeBytes;
  uint32_t lineSize = eSize * w;
  if (!stride) {
    stride = lineSize;
  }

  if (alloc->mHal.drvState.lod[0].mallocPtr) {
    const uint8_t *src = static_cast<const uint8_t *>(data);
    for (uint32_t z = zoff; z < (d + zoff); z++) {
      uint8_t *dst = GetOffsetPtr(alloc, xoff, yoff, z, lod,
                                  RS_ALLOCATION_CUBEMAP_FACE_POSITIVE_X);
      for (uint32_t line = yoff; line < (yoff + h); line++) {
        if (alloc->mHal.state.hasReferences) {
          alloc->incRefs(src, w);
          alloc->decRefs(dst, w);
        }
        memcpy(dst, src, lineSize);
        src += stride;
        dst += alloc->mHal.drvState.lod[lod].stride;
      }
    }
  }
}

void rsovAllocationRead1D(const Context *rsc, const Allocation *alloc,
                          uint32_t xoff, uint32_t lod, size_t count, void *data,
                          size_t sizeBytes) {
  const size_t eSize = alloc->mHal.state.type->getElementSizeBytes();
  const uint8_t *ptr =
      GetOffsetPtr(alloc, xoff, 0, 0, 0, RS_ALLOCATION_CUBEMAP_FACE_POSITIVE_X);
  if (data != ptr) {
    // Skip the copy if we are the same allocation. This can arise from
    // our Bitmap optimization, where we share the same storage.
    memcpy(data, ptr, count * eSize);
  }
}

void rsovAllocationRead2D(const Context *rsc, const Allocation *alloc,
                          uint32_t xoff, uint32_t yoff, uint32_t lod,
                          RsAllocationCubemapFace face, uint32_t w, uint32_t h,
                          void *data, size_t sizeBytes, size_t stride) {
  size_t eSize = alloc->mHal.state.elementSizeBytes;
  size_t lineSize = eSize * w;
  if (!stride) {
    stride = lineSize;
  }

  if (alloc->mHal.drvState.lod[0].mallocPtr) {
    uint8_t *dst = static_cast<uint8_t *>(data);
    const uint8_t *src = GetOffsetPtr(alloc, xoff, yoff, 0, lod, face);
    if (dst == src) {
      // Skip the copy if we are the same allocation. This can arise from
      // our Bitmap optimization, where we share the same storage.
      return;
    }

    for (uint32_t line = yoff; line < (yoff + h); line++) {
      memcpy(dst, src, lineSize);
      dst += stride;
      src += alloc->mHal.drvState.lod[lod].stride;
    }
  } else {
    ALOGE("Add code to readback from non-script memory");
  }
}

void rsovAllocationRead3D(const Context *rsc, const Allocation *alloc,
                          uint32_t xoff, uint32_t yoff, uint32_t zoff,
                          uint32_t lod, uint32_t w, uint32_t h, uint32_t d,
                          void *data, size_t sizeBytes, size_t stride) {
  uint32_t eSize = alloc->mHal.state.elementSizeBytes;
  uint32_t lineSize = eSize * w;
  if (!stride) {
    stride = lineSize;
  }

  if (alloc->mHal.drvState.lod[0].mallocPtr) {
    uint8_t *dst = static_cast<uint8_t *>(data);
    for (uint32_t z = zoff; z < (d + zoff); z++) {
      const uint8_t *src = GetOffsetPtr(alloc, xoff, yoff, z, lod,
                                        RS_ALLOCATION_CUBEMAP_FACE_POSITIVE_X);
      if (dst == src) {
        // Skip the copy if we are the same allocation. This can arise from
        // our Bitmap optimization, where we share the same storage.
        return;
      }

      for (uint32_t line = yoff; line < (yoff + h); line++) {
        memcpy(dst, src, lineSize);
        dst += stride;
        src += alloc->mHal.drvState.lod[lod].stride;
      }
    }
  }
}

void *rsovAllocationLock1D(const Context *rsc, const Allocation *alloc) {
  return alloc->mHal.drvState.lod[0].mallocPtr;
}

void rsovAllocationUnlock1D(const Context *rsc, const Allocation *alloc) {}

void rsovAllocationData1D_alloc(const Context *rsc, const Allocation *dstAlloc,
                                uint32_t dstXoff, uint32_t dstLod, size_t count,
                                const Allocation *srcAlloc, uint32_t srcXoff,
                                uint32_t srcLod) {}

void rsovAllocationData2D_alloc_script(
    const Context *rsc, const Allocation *dstAlloc, uint32_t dstXoff,
    uint32_t dstYoff, uint32_t dstLod, RsAllocationCubemapFace dstFace,
    uint32_t w, uint32_t h, const Allocation *srcAlloc, uint32_t srcXoff,
    uint32_t srcYoff, uint32_t srcLod, RsAllocationCubemapFace srcFace) {
  size_t elementSize = dstAlloc->getType()->getElementSizeBytes();
  for (uint32_t i = 0; i < h; i++) {
    uint8_t *dstPtr =
        GetOffsetPtr(dstAlloc, dstXoff, dstYoff + i, 0, dstLod, dstFace);
    uint8_t *srcPtr =
        GetOffsetPtr(srcAlloc, srcXoff, srcYoff + i, 0, srcLod, srcFace);
    memcpy(dstPtr, srcPtr, w * elementSize);
  }
}

void rsovAllocationData3D_alloc_script(
    const Context *rsc, const Allocation *dstAlloc, uint32_t dstXoff,
    uint32_t dstYoff, uint32_t dstZoff, uint32_t dstLod, uint32_t w, uint32_t h,
    uint32_t d, const Allocation *srcAlloc, uint32_t srcXoff, uint32_t srcYoff,
    uint32_t srcZoff, uint32_t srcLod) {
  uint32_t elementSize = dstAlloc->getType()->getElementSizeBytes();
  for (uint32_t j = 0; j < d; j++) {
    for (uint32_t i = 0; i < h; i++) {
      uint8_t *dstPtr =
          GetOffsetPtr(dstAlloc, dstXoff, dstYoff + i, dstZoff + j, dstLod,
                       RS_ALLOCATION_CUBEMAP_FACE_POSITIVE_X);
      uint8_t *srcPtr =
          GetOffsetPtr(srcAlloc, srcXoff, srcYoff + i, srcZoff + j, srcLod,
                       RS_ALLOCATION_CUBEMAP_FACE_POSITIVE_X);
      memcpy(dstPtr, srcPtr, w * elementSize);
    }
  }
}

void rsovAllocationData2D_alloc(
    const Context *rsc, const Allocation *dstAlloc, uint32_t dstXoff,
    uint32_t dstYoff, uint32_t dstLod, RsAllocationCubemapFace dstFace,
    uint32_t w, uint32_t h, const Allocation *srcAlloc, uint32_t srcXoff,
    uint32_t srcYoff, uint32_t srcLod, RsAllocationCubemapFace srcFace) {
  if (!dstAlloc->getIsScript() && !srcAlloc->getIsScript()) {
    rsc->setError(RS_ERROR_FATAL_DRIVER,
                  "Non-script allocation copies not "
                  "yet implemented.");
    return;
  }
  rsovAllocationData2D_alloc_script(rsc, dstAlloc, dstXoff, dstYoff, dstLod,
                                    dstFace, w, h, srcAlloc, srcXoff, srcYoff,
                                    srcLod, srcFace);
}

void rsovAllocationData3D_alloc(const Context *rsc, const Allocation *dstAlloc,
                                uint32_t dstXoff, uint32_t dstYoff,
                                uint32_t dstZoff, uint32_t dstLod, uint32_t w,
                                uint32_t h, uint32_t d,
                                const Allocation *srcAlloc, uint32_t srcXoff,
                                uint32_t srcYoff, uint32_t srcZoff,
                                uint32_t srcLod) {
  if (!dstAlloc->getIsScript() && !srcAlloc->getIsScript()) {
    rsc->setError(RS_ERROR_FATAL_DRIVER,
                  "Non-script allocation copies not "
                  "yet implemented.");
    return;
  }
  rsovAllocationData3D_alloc_script(rsc, dstAlloc, dstXoff, dstYoff, dstZoff,
                                    dstLod, w, h, d, srcAlloc, srcXoff, srcYoff,
                                    srcZoff, srcLod);
}

void rsovAllocationAdapterOffset(const Context *rsc, const Allocation *alloc) {
  // Get a base pointer to the new LOD
  const Allocation *base = alloc->mHal.state.baseAlloc;
  const Type *type = alloc->mHal.state.type;
  if (base == nullptr) {
    return;
  }

  const int lodBias = alloc->mHal.state.originLOD;
  uint32_t lodCount = rsMax(alloc->mHal.drvState.lodCount, (uint32_t)1);
  for (uint32_t lod = 0; lod < lodCount; lod++) {
    alloc->mHal.drvState.lod[lod] = base->mHal.drvState.lod[lod + lodBias];
    alloc->mHal.drvState.lod[lod].mallocPtr = GetOffsetPtr(
        alloc, alloc->mHal.state.originX, alloc->mHal.state.originY,
        alloc->mHal.state.originZ, lodBias,
        (RsAllocationCubemapFace)alloc->mHal.state.originFace);
  }
}

bool rsovAllocationAdapterInit(const Context *rsc, Allocation *alloc) {
// TODO: may need a RSoV Allocation here
#if 0
    DrvAllocation *drv = (DrvAllocation *)calloc(1, sizeof(DrvAllocation));
    if (!drv) {
        return false;
    }
    alloc->mHal.drv = drv;
#endif
  // We need to build an allocation that looks like a subset of the parent
  // allocation
  rsovAllocationAdapterOffset(rsc, alloc);

  return true;
}

void rsovAllocationSyncAll(const Context *rsc, const Allocation *alloc,
                           RsAllocationUsageType src) {
  // TODO: anything to do here?
}

void rsovAllocationMarkDirty(const Context *rsc, const Allocation *alloc) {
  // TODO: anything to do here?
}

void rsovAllocationResize(const Context *rsc, const Allocation *alloc,
                          const Type *newType, bool zeroNew) {
  // TODO: implement this
  // can this be done without copying, if the new size is greater than the
  // original?
}

void rsovAllocationGenerateMipmaps(const Context *rsc,
                                   const Allocation *alloc) {
  if (!alloc->mHal.drvState.lod[0].mallocPtr) {
    return;
  }
  uint32_t numFaces = alloc->getType()->getDimFaces() ? 6 : 1;
  for (uint32_t face = 0; face < numFaces; face++) {
    for (uint32_t lod = 0; lod < (alloc->getType()->getLODCount() - 1); lod++) {
      switch (alloc->getType()->getElement()->getSizeBits()) {
        case 32:
          mip8888(alloc, lod, (RsAllocationCubemapFace)face);
          break;
        case 16:
          mip565(alloc, lod, (RsAllocationCubemapFace)face);
          break;
        case 8:
          mip8(alloc, lod, (RsAllocationCubemapFace)face);
          break;
      }
    }
  }
}

uint32_t rsovAllocationGrallocBits(const Context *rsc, Allocation *alloc) {
  return 0;
}

void rsovAllocationUpdateCachedObject(const Context *rsc,
                                      const Allocation *alloc,
                                      rs_allocation *obj) {
  obj->p = alloc;
#ifdef __LP64__
  obj->unused1 = nullptr;
  obj->unused2 = nullptr;
  obj->unused3 = nullptr;
#endif
}

/*
 * Given a native window nw, find a graphics queue that supports presentation
 * to the surface of nw.
 */
RSoVSwapchain* RSoVSwapchain::Create(RSoVContext *ctxt, ANativeWindow *nw) {
    std::unique_ptr<RSoVSwapchain> chain(new RSoVSwapchain(ctxt));

    if (!chain) {
      return nullptr;
    }

    VkResult res;

    chain->mWidth = ANativeWindow_getWidth(nw);
    chain->mHeight = ANativeWindow_getHeight(nw);

    VkInstance instance = ctxt->getVulkanInstance();

    VkAndroidSurfaceCreateInfoKHR surface_create_info = {
      .sType = VK_STRUCTURE_TYPE_ANDROID_SURFACE_CREATE_INFO_KHR,
      .pNext = nullptr,
      .flags = 0,
      .window = nw,
    };

    VkSurfaceKHR surface;
    res = vkCreateAndroidSurfaceKHR(instance, &surface_create_info, nullptr,
                                    &surface);

    if (res != VK_SUCCESS) {
      ALOGE("CreateAndroidSurfaceKHR failed: error code=%d", res);
      return nullptr;
    }

    chain->mSurface = surface;

    // Iterate over each queue to learn whether it supports presenting:
    uint32_t queue_count = ctxt->getQueueCount();
    VkBool32 supportsPresent[queue_count];
    VkPhysicalDevice gpu = ctxt->getPhysicalDevice();
    for (uint32_t i = 0; i < queue_count; i++) {
      vkGetPhysicalDeviceSurfaceSupportKHR(gpu, i, surface, &supportsPresent[i]);
    }

    // Search for a graphics queue and a present queue in the array of queue
    // families, try to find one that supports both
    uint32_t graphics_queue_index = UINT32_MAX;
    uint32_t required_bits = VK_QUEUE_GRAPHICS_BIT |
      VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT;
    const auto &queue_props = ctxt->getQueueProperties();
    for (uint32_t i = 0; i < queue_count; i++) {
        if ((queue_props[i].queueFlags & required_bits) != 0) {
            if (supportsPresent[i] == VK_TRUE) {
                graphics_queue_index = i;
                break;
            }
        }
    }

    if (graphics_queue_index == UINT32_MAX) {
        ALOGE("Failed to find a queue that supports both graphics and present");
        return nullptr;
    }

    VkDevice device = ctxt->getDevice();

    vkGetDeviceQueue(device, graphics_queue_index, 0, &chain->mGraphicsQueue);

    // Get the list of VkFormats that are supported:
    uint32_t formatCount;
    res = vkGetPhysicalDeviceSurfaceFormatsKHR(gpu, surface,
                                               &formatCount, NULL);
    rsAssert(res == VK_SUCCESS);
    if (res != VK_SUCCESS) {
      return nullptr;
    }

    VkSurfaceFormatKHR surfFormats[formatCount];

    res = vkGetPhysicalDeviceSurfaceFormatsKHR(gpu, surface,
                                               &formatCount, surfFormats);
    rsAssert(res == VK_SUCCESS);
    if (res != VK_SUCCESS) {
      return nullptr;
    }

    // If the format list includes just one entry of VK_FORMAT_UNDEFINED,
    // the surface has no preferred format.  Otherwise, at least one
    // supported format will be returned.
    VkFormat format;
    if (formatCount == 1 && surfFormats[0].format == VK_FORMAT_UNDEFINED) {
        format = VK_FORMAT_B8G8R8A8_UNORM;
        ALOGV("swapchain image format is undefined. using B8G8R8A8_UNORM");
    } else {
        rsAssert(formatCount >= 1);
        format = surfFormats[0].format;
        ALOGV("swapchain image format: %d", format);
    }

    chain->mSurfaceFormat = format;

    VkSurfaceCapabilitiesKHR capabilities;
    res = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(gpu, surface,
                                                    &capabilities);
    rsAssert(res == VK_SUCCESS);
    if (res != VK_SUCCESS) {
      return nullptr;
    }

    VkExtent2D extent;
    if (capabilities.currentExtent.width == (uint32_t)-1) {
        extent.width = chain->mWidth;
        extent.height = chain->mHeight;
        ALOGV("window size: width=%d, height=%d", extent.width, extent.height);
    } else {
        extent = capabilities.currentExtent;
        ALOGV("surface capabilities: width=%d, height=%d", extent.width, extent.height);
    }

    chain->mExtent = { extent.width, extent.height, 0 };

    uint32_t desired = capabilities.minImageCount + 1;
    if (capabilities.maxImageCount > 0 &&
        desired > capabilities.maxImageCount) {
        desired = capabilities.maxImageCount;
    }

    VkSurfaceTransformFlagBitsKHR preTransform;
    if (capabilities.supportedTransforms &
        VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR) {
        preTransform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;
    } else {
        preTransform = capabilities.currentTransform;
    }

    VkSwapchainCreateInfoKHR chain_info = {
      .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
      .pNext = NULL,
      .surface = surface,
      .minImageCount = desired,
      .imageFormat = format,
      .imageExtent.width = extent.width,
      .imageExtent.height = extent.height,
      .preTransform = preTransform,
      .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
      .imageArrayLayers = 1,
      .presentMode = VK_PRESENT_MODE_FIFO_KHR,
      .oldSwapchain = VK_NULL_HANDLE,
      .clipped = false,
      .imageColorSpace = VK_COLORSPACE_SRGB_NONLINEAR_KHR,
      .imageUsage = VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                    VK_IMAGE_USAGE_STORAGE_BIT,  // usageFlags,
      .imageSharingMode = VK_SHARING_MODE_EXCLUSIVE,
      .queueFamilyIndexCount = 0,
      .pQueueFamilyIndices = NULL,
    };

    VkSwapchainKHR swapchain;

    res = vkCreateSwapchainKHR(device, &chain_info, NULL, &swapchain);
    rsAssert(res == VK_SUCCESS);
    if (res != VK_SUCCESS) {
      return nullptr;
    }

    chain->mVulkanSwapchain = swapchain;

    uint32_t image_count;
    res = vkGetSwapchainImagesKHR(device, swapchain, &image_count, NULL);
    rsAssert(res == VK_SUCCESS);
    if (res != VK_SUCCESS) {
      return nullptr;
    }

    VkImage images[image_count];
    res = vkGetSwapchainImagesKHR(device, swapchain, &image_count, images);
    rsAssert(res == VK_SUCCESS);
    if (res != VK_SUCCESS) {
      return nullptr;
    }

    for (uint32_t i = 0; i < image_count; i++) {
        RSoVSwapchainBuffer sc_buffer;

        sc_buffer.image = images[i];

        VkImageViewCreateInfo view_info = {
          .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
          .pNext = NULL,
          .format = format,
          .components = {
            .r = VK_COMPONENT_SWIZZLE_R,
            .g = VK_COMPONENT_SWIZZLE_G,
            .b = VK_COMPONENT_SWIZZLE_B,
            .a = VK_COMPONENT_SWIZZLE_A,
          },
          .subresourceRange = {
            .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
            .baseMipLevel = 0,
            .levelCount = 1,
            .baseArrayLayer = 0,
            .layerCount = 1,
          },
          .viewType = VK_IMAGE_VIEW_TYPE_2D,
          .flags = 0,
          .image = sc_buffer.image,
        };

        // TODO: Do we need to set the layout (using a memory barrier)?
        res = vkCreateImageView(device, &view_info, NULL, &sc_buffer.view);
        rsAssert(res == VK_SUCCESS);
        if (res != VK_SUCCESS) {
          return nullptr;
        }

        chain->mBuffers.push_back(sc_buffer);
    }

    chain->mCurrentBuffer = 0;

    return chain.release();
}

RSoVSwapchain::~RSoVSwapchain() {
  VkDevice device = mRSoV->getDevice();
  for (auto swapchain_image : mBuffers) {
    vkDestroyImageView(device, swapchain_image.view, NULL);
  }
  vkDestroySwapchainKHR(device, mVulkanSwapchain, NULL);
  vkDestroySurfaceKHR(mRSoV->getVulkanInstance(), mSurface, nullptr);
}

RSoVSwapchainBuffer *RSoVSwapchain::acquireImage() {
    std::unique_ptr<RSoVSwapchainBuffer> chain_image(new RSoVSwapchainBuffer);

    VkResult res;

    VkDevice device = mRSoV->getDevice();

    VkSemaphoreCreateInfo semaphoreCreateInfo = {
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
        .pNext = NULL,
        .flags = 0
    };

    res = vkCreateSemaphore(device, &semaphoreCreateInfo, NULL, &mSemComplete);
    if (res != VK_SUCCESS) {
        ALOGE("Failed to create swapchain completion semaphore");
        return nullptr;
    }

    // Get the index of the next available swapchain image:
    res = vkAcquireNextImageKHR(device, mVulkanSwapchain, UINT64_MAX,
                                mSemComplete, VK_NULL_HANDLE, &mCurrentBuffer);

    // TODO: Deal with the VK_SUBOPTIMAL_KHR and VK_ERROR_OUT_OF_DATE_KHR
    if (res != VK_SUCCESS) {
        ALOGE("Failed to acquire swapchain image");
        return nullptr;
    }

    chain_image->image = mBuffers[mCurrentBuffer].image;
    // TODO: It seems that we don't need views for swapchain images
    chain_image->view = mBuffers[mCurrentBuffer].view;

    return chain_image.release();
}

void rsovAllocationSetSurface(const Context *rsc, Allocation *alloc,
                              ANativeWindow *nw) {
    RSoVHal *hal = (RSoVHal *)rsc->mHal.drv;
    RSoVContext *rsov = (RSoVContext *)hal->mRSoV;
    RSoVAllocation *drv = (RSoVAllocation *)alloc->mHal.drv;

    // CreateAndroidSurface() would fail if nw is already connected.
    if (nw) {
      native_window_api_disconnect(nw, NATIVE_WINDOW_API_CPU);
    }

    drv->setSurface(rsov, nw);
}

void rsovAllocationIoSend(const Context *rsc, Allocation *alloc) {
    RSoVAllocation *drv = (RSoVAllocation *)alloc->mHal.drv;
    int r;
    r = drv->present();
    rsAssert (r == 0);
}

void rsovAllocationIoReceive(const Context *rsc, Allocation *alloc) {
    // TODO: Is this enough?
    if (alloc->mHal.state.yuv) {
        DeriveYUVLayout(alloc->mHal.state.yuv, &alloc->mHal.drvState);
    }
}

void rsovAllocationElementData(const Context *rsc, const Allocation *alloc,
                               uint32_t x, uint32_t y, uint32_t z,
                               const void *data, uint32_t cIdx,
                               size_t sizeBytes) {
  uint8_t *ptr =
      GetOffsetPtr(alloc, x, y, z, 0, RS_ALLOCATION_CUBEMAP_FACE_POSITIVE_X);

  const Element *e = alloc->mHal.state.type->getElement()->getField(cIdx);
  ptr += alloc->mHal.state.type->getElement()->getFieldOffsetBytes(cIdx);

  if (alloc->mHal.state.hasReferences) {
    e->incRefs(data);
    e->decRefs(ptr);
  }

  memcpy(ptr, data, sizeBytes);
}

void rsovAllocationElementRead(const Context *rsc, const Allocation *alloc,
                               uint32_t x, uint32_t y, uint32_t z, void *data,
                               uint32_t cIdx, size_t sizeBytes) {
  uint8_t *ptr =
      GetOffsetPtr(alloc, x, y, z, 0, RS_ALLOCATION_CUBEMAP_FACE_POSITIVE_X);

  const Element *e = alloc->mHal.state.type->getElement()->getField(cIdx);
  ptr += alloc->mHal.state.type->getElement()->getFieldOffsetBytes(cIdx);

  memcpy(data, ptr, sizeBytes);
}
