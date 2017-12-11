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

#include "system/window.h"
#include <vulkan/vulkan.h>

#include <vector>

#include "rsDefines.h"
#include "rs_hal.h"

// #define USE_DEVICE_LOCAL_MEMORY 1
// #define USE_IMAGE 1
// #define HOST_VISIBLE_IMAGE 1
// #define USE_STORAGE_IMAGE 1

struct ANativeWindow;
struct ANativeWindowBuffer;

extern "C" {

typedef struct rsov_type_s {
  uint32_t num_dim;
  uint32_t dim0;
  uint32_t dim1;
  uint32_t dim2;
  uint32_t dim3;
  uint32_t element_size;
  uint32_t reserved0;  // To maintain 16-byte alignment (kMinimumRSAlignment)
  uint32_t reserved1;  // To maintain 16-byte alignment (kMinimumRSAlignment)
} rsov_type_t;

typedef struct rsov_allocation_s {
  rsov_type_t type;
  char data[];
} rsov_allocation_t;
}

namespace android {
namespace renderscript {

class Allocation;
class Context;
class Type;

namespace rsov {

class RSoVContext;

// A Wrapper for a Vulkan Buffer
class RSoVBuffer {
 public:
  RSoVBuffer(RSoVContext *context, size_t bufferSize, bool device_local = false);
  ~RSoVBuffer();

  const VkDescriptorBufferInfo *getBufferInfo() const { return &mBufferInfo; }
  char *getHostPtr() const { return mPtr; }
  VkBuffer getVkBuffer() const { return mBuf; }
  size_t getSize() const { return mBufferInfo.range; }
  VkDeviceMemory getMemoryObject() const { return mMem; }

 private:
  void InitBuffer(size_t size, bool device_local=false);
  char *mPtr;  // Host pointer to mmapped device memory for the Buffer
  VkBuffer mBuf;
  VkDescriptorBufferInfo mBufferInfo;
  RSoVContext *mRSoV;
  VkDevice mDevice;
  VkDeviceMemory mMem;
};

// A Wrapper for a Vulkan Image
class RSoVImage {
public:
  static RSoVImage *Create(RSoVContext *context, const Type &type);

  RSoVImage() {}

#ifdef HOST_VISIBLE_IMAGE
  char *getHostPtr() const { return mPtr; }
#endif
  VkImage getVkImage() const { return mImage; }
  const VkDescriptorImageInfo &getImageInfo() const { return mImageInfo; }
  VkImageLayout getImageLayout() const { return mImageInfo.imageLayout; }
  VkExtent3D getExtent() const { return mExtent; }

private:
#ifdef HOST_VISIBLE_IMAGE
  char *mPtr;
#endif
  VkImage mImage;
  VkDescriptorImageInfo mImageInfo;
  VkImageView mImageView;
  VkDeviceMemory mMem;
  VkExtent3D mExtent;
  VkFormat mFormat;
};

struct RSoVSwapchainBuffer {
  VkImage image;
  VkImageView view;
  VkDescriptorImageInfo image_info;
};

class RSoVSwapchain {
public:
  ~RSoVSwapchain();
  static RSoVSwapchain *Create(RSoVContext *ctxt, ANativeWindow *nw);

  RSoVSwapchainBuffer *acquireImage();
  VkSwapchainKHR getVulkanSwapchain() const { return mVulkanSwapchain; }
  uint32_t getBufferIndex() const { return mCurrentBuffer; }

  VkResult present(const RSoVSwapchainBuffer &image, VkSemaphore *ready);

  uint32_t getWidth() const { return mWidth; }
  uint32_t getHeight() const { return mHeight; }

  VkQueue getQueue() const { return mGraphicsQueue; }

  VkExtent3D mExtent;

  VkSemaphore mSemComplete;

private:
  RSoVSwapchain(RSoVContext *rsov) : mRSoV(rsov) {}

  // The following fields are used for USAGE_IO_OUTPUT
  // Begin--
  RSoVContext *mRSoV;
  uint32_t mWidth;
  uint32_t mHeight;
  VkSurfaceKHR mSurface;
  // Graphics queue. Used to present swap chain images.
  VkQueue mGraphicsQueue;
  VkFormat mSurfaceFormat;
  VkSwapchainKHR mVulkanSwapchain;
  std::vector<RSoVSwapchainBuffer> mBuffers;
  uint32_t mCurrentBuffer;
  //VkSemaphore mSemReady;
  // --End
};

class RSoVAllocation {
 public:
  RSoVAllocation(RSoVContext *context, const Type *type, size_t bufferSize);
  ~RSoVAllocation() {
    delete mBuffer;
#ifdef USE_DEVICE_LOCAL_MEMORY
    delete mBufferDeviceLocal;
#endif
  }

  const Type *getType() const { return mType; }
  bool isBackedByImage() const {
    return mBackedByImage
#ifdef USE_IMAGE
      && mImage != nullptr
#endif
      ;
  }
  void setBackedByImage() { mBackedByImage = true; }
  uint32_t getWidth() const { return mWidth; }
  uint32_t getHeight() const { return mHeight; }
  uint32_t getDepth() const { return mDepth; }
  RSoVBuffer *getBuffer() const { return mBuffer; }
#ifdef USE_DEVICE_LOCAL_MEMORY
  RSoVBuffer *getDeviceLocalBuffer() const { return mBufferDeviceLocal; }
#endif
#ifdef USE_IMAGE
  RSoVImage *getImage() const { return mImage; }
#endif
  rsov_type_t *getRSoVType() const {
    return &reinterpret_cast<rsov_allocation_t *>(mBuffer->getHostPtr())->type;
  }
  // TODO: rename this to getDataPtr()
  char *getHostPtr() const {

#if defined(USE_IMAGE) && defined(HOST_VISIBLE_IMAGE)
    if (mBackedByImage) {
      return mImage->getHostPtr();
    }
#endif

    return &reinterpret_cast<rsov_allocation_t *>(mBuffer->getHostPtr())
                ->data[0];
  }

  void setSurface(RSoVContext *, ANativeWindow *);
  int present();

  RSoVSwapchain *getSwapchain() { return mSwapchain.get(); }

 public:
  ANativeWindowBuffer *wndBuffer;
  ANativeWindow *wndSurface;
  void *mSurfacePtr;

 private:
  RSoVContext *mRSoV;
  RSoVBuffer *mBuffer;
#ifdef USE_DEVICE_LOCAL_MEMORY
  RSoVBuffer *mBufferDeviceLocal;
#endif
#ifdef USE_IMAGE
  RSoVImage *mImage;
#endif
  const Type *mType;
  bool mBackedByImage;
  const uint32_t mWidth;
  const uint32_t mHeight;
  const uint32_t mDepth;

  std::unique_ptr<RSoVSwapchain> mSwapchain;
  std::unique_ptr<RSoVSwapchainBuffer> mSwapchainImage;
};

}  // namespace rsov
}  // namespace renderscript
}  // namespace android

extern bool rsovAllocationInit(const android::renderscript::Context *rsc,
                               android::renderscript::Allocation *alloc,
                               bool forceZero);

extern void rsovAllocationDestroy(const android::renderscript::Context *rsc,
                                  android::renderscript::Allocation *alloc);

extern void rsovAllocationData1D(const android::renderscript::Context *rsc,
                                 const android::renderscript::Allocation *alloc,
                                 uint32_t xoff, uint32_t lod, size_t count,
                                 const void *data, size_t sizeBytes);

extern void rsovAllocationData2D(const android::renderscript::Context *rsc,
                                 const android::renderscript::Allocation *alloc,
                                 uint32_t xoff, uint32_t yoff, uint32_t lod,
                                 RsAllocationCubemapFace face, uint32_t w,
                                 uint32_t h, const void *data, size_t sizeBytes,
                                 size_t stride);

extern void rsovAllocationData3D(const android::renderscript::Context *rsc,
                                 const android::renderscript::Allocation *alloc,
                                 uint32_t xoff, uint32_t yoff, uint32_t zoff,
                                 uint32_t lod, uint32_t w, uint32_t h,
                                 uint32_t d, const void *data, size_t sizeBytes,
                                 size_t stride);

extern void rsovAllocationRead1D(const android::renderscript::Context *rsc,
                                 const android::renderscript::Allocation *alloc,
                                 uint32_t xoff, uint32_t lod, size_t count,
                                 void *data, size_t sizeBytes);

extern void rsovAllocationRead2D(const android::renderscript::Context *rsc,
                                 const android::renderscript::Allocation *alloc,
                                 uint32_t xoff, uint32_t yoff, uint32_t lod,
                                 RsAllocationCubemapFace face, uint32_t w,
                                 uint32_t h, void *data, size_t sizeBytes,
                                 size_t stride);

extern void rsovAllocationRead3D(const android::renderscript::Context *rsc,
                                 const android::renderscript::Allocation *alloc,
                                 uint32_t xoff, uint32_t yoff, uint32_t zoff,
                                 uint32_t lod, uint32_t w, uint32_t h,
                                 uint32_t d, void *data, size_t sizeBytes,
                                 size_t stride);

extern void *rsovAllocationLock1D(
    const android::renderscript::Context *rsc,
    const android::renderscript::Allocation *alloc);

extern void rsovAllocationUnlock1D(
    const android::renderscript::Context *rsc,
    const android::renderscript::Allocation *alloc);

extern void rsovAllocationData1D_alloc(
    const android::renderscript::Context *rsc,
    const android::renderscript::Allocation *dstAlloc, uint32_t dstXoff,
    uint32_t dstLod, size_t count,
    const android::renderscript::Allocation *srcAlloc, uint32_t srcXoff,
    uint32_t srcLod);

extern void rsovAllocationData2D_alloc_script(
    const android::renderscript::Context *rsc,
    const android::renderscript::Allocation *dstAlloc, uint32_t dstXoff,
    uint32_t dstYoff, uint32_t dstLod, RsAllocationCubemapFace dstFace,
    uint32_t w, uint32_t h, const android::renderscript::Allocation *srcAlloc,
    uint32_t srcXoff, uint32_t srcYoff, uint32_t srcLod,
    RsAllocationCubemapFace srcFace);

extern void rsovAllocationData2D_alloc(
    const android::renderscript::Context *rsc,
    const android::renderscript::Allocation *dstAlloc, uint32_t dstXoff,
    uint32_t dstYoff, uint32_t dstLod, RsAllocationCubemapFace dstFace,
    uint32_t w, uint32_t h, const android::renderscript::Allocation *srcAlloc,
    uint32_t srcXoff, uint32_t srcYoff, uint32_t srcLod,
    RsAllocationCubemapFace srcFace);

extern void rsovAllocationData3D_alloc_script(
    const android::renderscript::Context *rsc,
    const android::renderscript::Allocation *dstAlloc, uint32_t dstXoff,
    uint32_t dstYoff, uint32_t dstZoff, uint32_t dstLod, uint32_t w, uint32_t h,
    uint32_t d, const android::renderscript::Allocation *srcAlloc,
    uint32_t srcXoff, uint32_t srcYoff, uint32_t srcZoff, uint32_t srcLod);

extern void rsovAllocationData3D_alloc(
    const android::renderscript::Context *rsc,
    const android::renderscript::Allocation *dstAlloc, uint32_t dstXoff,
    uint32_t dstYoff, uint32_t dstZoff, uint32_t dstLod, uint32_t w, uint32_t h,
    uint32_t d, const android::renderscript::Allocation *srcAlloc,
    uint32_t srcXoff, uint32_t srcYoff, uint32_t srcZoff, uint32_t srcLod);

extern void rsovAllocationAdapterOffset(
    const android::renderscript::Context *rsc,
    const android::renderscript::Allocation *alloc);

extern bool rsovAllocationAdapterInit(const android::renderscript::Context *rsc,
                                      android::renderscript::Allocation *alloc);

extern void rsovAllocationSyncAll(
    const android::renderscript::Context *rsc,
    const android::renderscript::Allocation *alloc, RsAllocationUsageType src);

extern void rsovAllocationMarkDirty(
    const android::renderscript::Context *rsc,
    const android::renderscript::Allocation *alloc);

extern void rsovAllocationResize(const android::renderscript::Context *rsc,
                                 const android::renderscript::Allocation *alloc,
                                 const android::renderscript::Type *newType,
                                 bool zeroNew);

extern void rsovAllocationGenerateMipmaps(
    const android::renderscript::Context *rsc,
    const android::renderscript::Allocation *alloc);

extern uint32_t rsovAllocationGrallocBits(
    const android::renderscript::Context *rsc,
    android::renderscript::Allocation *alloc);

extern void rsovAllocationUpdateCachedObject(
    const android::renderscript::Context *rsc,
    const android::renderscript::Allocation *alloc,
    android::renderscript::rs_allocation *obj);

extern void rsovAllocationSetSurface(const android::renderscript::Context *rsc,
                                     android::renderscript::Allocation *alloc,
                                     ANativeWindow *nw);

extern void rsovAllocationIoSend(const android::renderscript::Context *rsc,
                                 android::renderscript::Allocation *alloc);

extern void rsovAllocationIoReceive(const android::renderscript::Context *rsc,
                                    android::renderscript::Allocation *alloc);

extern void rsovAllocationElementData(
    const android::renderscript::Context *rsc,
    const android::renderscript::Allocation *alloc, uint32_t x, uint32_t y,
    uint32_t z, const void *data, uint32_t cIdx, size_t sizeBytes);

extern void rsovAllocationElementRead(
    const android::renderscript::Context *rsc,
    const android::renderscript::Allocation *alloc, uint32_t x, uint32_t y,
    uint32_t z, void *data, uint32_t cIdx, size_t sizeBytes);

#endif  // RSOV_ALLOCATION_H
