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

#include "rsovContext.h"

#include <vector>

#include "rsUtils.h"

#define NELEM(x) (sizeof(x) / sizeof((x)[0]))

namespace android {
namespace renderscript {
namespace rsov {

RSoVContext* RSoVContext::mContext = nullptr;
std::once_flag RSoVContext::mInitFlag;

namespace {

typedef struct {
  VkLayerProperties properties;
  std::vector<VkExtensionProperties> extensions;
} layer_properties;

std::vector<const char *> instance_extension_names {
  VK_KHR_SURFACE_EXTENSION_NAME,
  VK_KHR_ANDROID_SURFACE_EXTENSION_NAME
};

std::vector<layer_properties> instance_layer_properties;
std::vector<const char *> instance_layer_names;

VkResult init_global_extension_properties(layer_properties &layer_props) {
  VkExtensionProperties *instance_extensions;
  uint32_t instance_extension_count;
  VkResult res;
  char *layer_name = NULL;

  layer_name = layer_props.properties.layerName;

  do {
    res = vkEnumerateInstanceExtensionProperties(layer_name,
                                                 &instance_extension_count,
                                                 NULL);
    if (res != VK_SUCCESS || instance_extension_count == 0) {
      return res;
    }

    layer_props.extensions.resize(instance_extension_count);
    instance_extensions = layer_props.extensions.data();
    res = vkEnumerateInstanceExtensionProperties(layer_name,
                                                 &instance_extension_count,
                                                 instance_extensions);
  } while (res == VK_INCOMPLETE);

  return res;
}

VkResult init_global_layer_properties() {
  uint32_t instance_layer_count;
  VkLayerProperties *vk_props = NULL;
  VkResult res;

  do {
    res = vkEnumerateInstanceLayerProperties(&instance_layer_count, NULL);
    if (res != VK_SUCCESS || instance_layer_count == 0) {
      return res;
    }

    vk_props = (VkLayerProperties *) realloc(vk_props,
                                             instance_layer_count * sizeof(VkLayerProperties));

    res =
      vkEnumerateInstanceLayerProperties(&instance_layer_count, vk_props);
  } while (res == VK_INCOMPLETE);

  /*
   * Now gather the extension list for each instance layer.
   */
  for (uint32_t i = 0; i < instance_layer_count; i++) {
    layer_properties layer_props;
    layer_props.properties = vk_props[i];
    res = init_global_extension_properties(layer_props);
    if (res)
      return res;
    instance_layer_properties.push_back(layer_props);
  }
  free(vk_props);

  return res;
}

}  // anonymous namespace

bool RSoVContext::Initialize(char const* const name) {
  if (init_global_layer_properties() != VK_SUCCESS) {
    return false;
  }

  // Initialize instance
  VkApplicationInfo appInfo = {
      .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
      .pNext = nullptr,
      .pApplicationName = name,  // TODO: set to app name
      .applicationVersion = 1,
      .pEngineName = name,
      .engineVersion = 1,
      .apiVersion = VK_API_VERSION_1_0};

  VkInstanceCreateInfo instInfo = {
      .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
      .pNext = nullptr,
      .flags = 0,
      .pApplicationInfo = &appInfo,
      .enabledLayerCount = (uint32_t)instance_layer_names.size(),
      .ppEnabledLayerNames = instance_layer_names.size() ? instance_layer_names.data() : nullptr,
      .enabledExtensionCount = (uint32_t)instance_extension_names.size(),
      .ppEnabledExtensionNames = instance_extension_names.data(),
  };

  VkResult res;
  res = vkCreateInstance(&instInfo, nullptr, &mInstance);
  rsAssert(res == VK_SUCCESS);

  if (res != VK_SUCCESS) {
    return false;
  }

  // Enumerate devices
  uint32_t gpu_count;

  res = vkEnumeratePhysicalDevices(mInstance, &gpu_count, nullptr);
  if (gpu_count == 0) {
    return false;
  }

  std::vector<VkPhysicalDevice> GPUs(gpu_count);

  res = vkEnumeratePhysicalDevices(mInstance, &gpu_count, GPUs.data());
  if (!(res == VK_SUCCESS && gpu_count > 0)) {
    return false;
  }

  mGPU = GPUs[0];

#if 0  // DEBUGGING
  VkFormatProperties prop;
  vkGetPhysicalDeviceFormatProperties(mGPU,
                                      VK_FORMAT_R8G8B8A8_UINT,
                                      &prop);
  ALOGV("rgba8ui support flags linear tiling = 0x%08X", prop.linearTilingFeatures);
  ALOGV("rgba8ui support flags optimal tiling = 0x%08X", prop.optimalTilingFeatures);
  ALOGV("rgba8ui support flags buffer = 0x%08X", prop.bufferFeatures);
#endif

  // Get device memory properties
  vkGetPhysicalDeviceMemoryProperties(mGPU, &mMemoryProperties);

  const uint32_t memoryCount = mMemoryProperties.memoryTypeCount;

  // Initialize device

  float queuePriorities[] = {0.0};

  VkDeviceQueueCreateInfo queueInfo = {
      .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
      .pNext = nullptr,
      .queueCount = 1,
      .pQueuePriorities = queuePriorities,
  };

  std::vector<const char *> device_extension_names{
    VK_KHR_SWAPCHAIN_EXTENSION_NAME
  };

  VkDeviceCreateInfo deviceInfo = {
      .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
      .pNext = nullptr,
      .queueCreateInfoCount = 1,
      .pQueueCreateInfos = &queueInfo,
      .enabledExtensionCount = (uint32_t)device_extension_names.size(),
      .ppEnabledExtensionNames = device_extension_names.data(),
      .pEnabledFeatures = nullptr,
  };

  res = vkCreateDevice(mGPU, &deviceInfo, nullptr, &mDevice);
  if (res != VK_SUCCESS) {
    return false;
  }

  // Initialize queue family index
  uint32_t queueCount;

  vkGetPhysicalDeviceQueueFamilyProperties(mGPU, &queueCount, nullptr);
  if (queueCount == 0) {
    return false;
  }

  std::vector<VkQueueFamilyProperties> queueProps(queueCount);

  vkGetPhysicalDeviceQueueFamilyProperties(mGPU, &queueCount,
                                           queueProps.data());
  if (queueCount == 0) {
    return false;
  }

  mQueueCount = queueCount;

  uint32_t queueFamilyIndex = UINT_MAX;
  bool found = false;
  for (unsigned int i = 0; i < queueCount; i++) {
    if (queueProps[i].queueFlags & VK_QUEUE_COMPUTE_BIT) {
      queueFamilyIndex = i;
      found = true;
      break;
    }
  }

  if (!found) {
    return false;
  }

  mQueueProperties.swap(queueProps);

  // Create a device queue

  vkGetDeviceQueue(mDevice, queueFamilyIndex, 0, &mQueue);

  // Create command pool

  VkCommandPoolCreateInfo cmd_pool_info = {
      .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
      .pNext = nullptr,
      .queueFamilyIndex = queueFamilyIndex,
      .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,
  };

  res = vkCreateCommandPool(mDevice, &cmd_pool_info, nullptr, &mCmdPool);
  if (res != VK_SUCCESS) {
    return false;
  }

  return true;
}

bool RSoVContext::MemoryTypeFromProperties(uint32_t typeBits,
                                           VkFlags requirements_mask,
                                           uint32_t* typeIndex) {
  const uint32_t memoryCount = mMemoryProperties.memoryTypeCount;
  for (uint32_t i = 0; i < memoryCount && typeBits; i++, typeBits >>= 1) {
    if ((typeBits & 1) == 1) {
      const uint32_t prop = mMemoryProperties.memoryTypes[i].propertyFlags;
      if ((prop & requirements_mask) == requirements_mask) {
        *typeIndex = i;
        return true;
      }
    }
  }

  return false;
}

RSoVContext::RSoVContext() {}

RSoVContext::~RSoVContext() {}

RSoVContext* RSoVContext::create() {
  std::call_once(mInitFlag, []() {
    std::unique_ptr<RSoVContext> context(new RSoVContext());
    char engineName[] = "RSoV";

    if (context && context->Initialize(engineName)) {
      mContext = context.release();
    }
  });
  return mContext;
}

}  // namespace rsov
}  // namespace renderscript
}  // namespace android
