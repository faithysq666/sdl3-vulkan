#include "pickPhysicalDevice.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <vulkan/vulkan.h>

VkPhysicalDevice pickPhysicalDevice(VkInstance instance, VkSurfaceKHR surface,
                                    DeviceExtensionList devExts) {
  uint32_t deviceCount = 0;
  vkEnumeratePhysicalDevices(instance, &deviceCount, NULL);

  if (deviceCount == 0) {
    fprintf(stderr, "No Vulkan-capable GPUs found!\n");
    return VK_NULL_HANDLE;
  }

  VkPhysicalDevice devices[deviceCount];
  vkEnumeratePhysicalDevices(instance, &deviceCount, devices);

  for (uint32_t i = 0; i < deviceCount; i++) {
    VkPhysicalDevice device = devices[i];
    VkPhysicalDeviceProperties props;
    vkGetPhysicalDeviceProperties(device, &props);

    // 检查 Vulkan 版本
    if (props.apiVersion < VK_API_VERSION_1_3)
      continue;

    // 检查队列族
    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, NULL);
    if (queueFamilyCount == 0)
      continue;

    VkQueueFamilyProperties queueFamilies[queueFamilyCount];
    vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount,
                                             queueFamilies);

    bool supportsGraphicsAndPresent = false;
    for (uint32_t j = 0; j < queueFamilyCount; j++) {
      if (queueFamilies[j].queueFlags & VK_QUEUE_GRAPHICS_BIT) {
        VkBool32 presentSupport = VK_FALSE;
        vkGetPhysicalDeviceSurfaceSupportKHR(device, j, surface,
                                             &presentSupport);
        if (presentSupport) {
          supportsGraphicsAndPresent = true;
          break;
        }
      }
    }
    if (!supportsGraphicsAndPresent)
      continue;

    // 检查扩展
    uint32_t extCount = 0;
    vkEnumerateDeviceExtensionProperties(device, NULL, &extCount, NULL);
    if (extCount == 0)
      continue;

    VkExtensionProperties availableExts[extCount];
    vkEnumerateDeviceExtensionProperties(device, NULL, &extCount,
                                         availableExts);

    bool supportsAllRequired = true;
    for (uint32_t k = 0; k < devExts.count; k++) {
      bool found = false;
      for (uint32_t m = 0; m < extCount; m++) {
        if (strcmp(availableExts[m].extensionName, devExts.names[k]) == 0) {
          found = true;
          break;
        }
      }
      if (!found) {
        supportsAllRequired = false;
        break;
      }
    }
    if (!supportsAllRequired)
      continue;

    // 找到合适的设备
    return device;
  }

  fprintf(stderr, "Failed to find a suitable GPU!\n");
  return VK_NULL_HANDLE;
}
