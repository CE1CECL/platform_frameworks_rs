#ifndef RSOV_CONTEXT_H
#define RSOV_CONTEXT_H

#include <mutex>
#include <vulkan/vulkan.h>

namespace android {
namespace renderscript {

class RsdCpuReference;

namespace rsov {

class RSoVContext {
 public:
  static RSoVContext* create();
  ~RSoVContext();

  VkDevice getDevice() const { return mDevice; }
  VkQueue getQueue() const { return mQueue; }
  VkCommandPool getCmdPool() const { return mCmdPool; }

  bool MemoryTypeFromProperties(uint32_t typeBits,
                                VkFlags requirements_mask,
                                uint32_t *typeIndex);

 private:
  RSoVContext();

  void Initialize(char const *const name);

  static RSoVContext* mContext;
  static std::once_flag mInitFlag;

  VkInstance mInstance;
  VkPhysicalDevice mGPU;
  VkDevice mDevice;
  VkPhysicalDeviceMemoryProperties mMemoryProperties;
  VkQueue mQueue;
  VkCommandPool mCmdPool;
};

}  // namespace rsov
}  // namespace renderscript
}  // namespace android

#endif  // RSOV_CONTEXT_H
