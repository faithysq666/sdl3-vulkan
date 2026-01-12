#include "createLogicalDevice.h"

#include <assert.h>
#include <stdlib.h>

DeviceAndQueue createLogicalDevice(VkPhysicalDevice physicalDevice,
                                   VkSurfaceKHR surface,
                                   const char *const *requiredExtensions,
                                   uint32_t extensionCount) {
  // 1. 找队列族（同时支持图形和呈现）
  uint32_t queueFamilyCount = 0;
  vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &queueFamilyCount,
                                           NULL);

  VkQueueFamilyProperties *queueFamilies = (VkQueueFamilyProperties *)malloc(
      sizeof(VkQueueFamilyProperties) * queueFamilyCount);
  vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &queueFamilyCount,
                                           queueFamilies);

  uint32_t unifiedIndex = UINT32_MAX;
  for (uint32_t i = 0; i < queueFamilyCount; i++) {
    VkBool32 presentSupport = VK_FALSE;
    vkGetPhysicalDeviceSurfaceSupportKHR(physicalDevice, i, surface,
                                         &presentSupport);

    if ((queueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) &&
        presentSupport) {
      unifiedIndex = i;
      break;
    }
  }
  free(queueFamilies);
  assert(unifiedIndex != UINT32_MAX &&
         "No graphics+present queue family found!");

  // 2. 特性链
  VkPhysicalDeviceFeatures2 features2 = {
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
  VkPhysicalDeviceVulkan13Features features13 = {
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,
      .dynamicRendering = VK_TRUE};
  VkPhysicalDeviceExtendedDynamicStateFeaturesEXT extendedDynamicState = {
      .sType =
          VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_FEATURES_EXT,
      .extendedDynamicState = VK_TRUE};
  features2.pNext = &features13;
  features13.pNext = &extendedDynamicState;

  // 3. 队列创建信息
  float queuePriority = 1.0f;
  VkDeviceQueueCreateInfo queueCreateInfo = {
      .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
      .queueFamilyIndex = unifiedIndex,
      .queueCount = 1,
      .pQueuePriorities = &queuePriority};

  // 4. 设备创建信息
  VkDeviceCreateInfo deviceCreateInfo = {
      .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
      .pNext = &features2,
      .queueCreateInfoCount = 1,
      .pQueueCreateInfos = &queueCreateInfo,
      .enabledExtensionCount = extensionCount,
      .ppEnabledExtensionNames = requiredExtensions};

  DeviceAndQueue result = {VK_NULL_HANDLE, VK_NULL_HANDLE};
  VkResult vkRes =
      vkCreateDevice(physicalDevice, &deviceCreateInfo, NULL, &result.device);
  assert(vkRes == VK_SUCCESS && "Failed to create logical device!");

  // 5. 获取队列（统一队列）
  vkGetDeviceQueue(result.device, unifiedIndex, 0, &result.Queue);

  return result;
}
