#pragma once
#include "vulkan_extra_types.h"
#include <vulkan/vulkan.h>

#ifdef __cplusplus
extern "C" {
#endif

VkPhysicalDevice pickPhysicalDevice(VkInstance instance,
                                    VkSurfaceKHR surface,
                                    DeviceExtensionList devExts);

#ifdef __cplusplus
}
#endif
