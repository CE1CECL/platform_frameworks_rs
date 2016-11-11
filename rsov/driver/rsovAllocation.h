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

  //TODO: add an underneath buffer too

};

}  // namespace rsov
}  // namespace renderscript
}  // namespace android

extern bool rsovAllocationInit(const android::renderscript::Context *rsc,
                               android::renderscript::Allocation *alloc,
                               bool forceZero);

extern void rsovAllocationDestroy(const android::renderscript::Context *rsc,
                                  android::renderscript::Allocation *alloc);

#endif  // RSOV_ALLOCATION_H
