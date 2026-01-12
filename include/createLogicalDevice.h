#pragma once

#include "vulkan_extra_types.h"

DeviceAndQueue createLogicalDevice(VkPhysicalDevice physicalDevice,
                                   VkSurfaceKHR surface,
                                   const char *const *requiredExtensions,
                                   uint32_t extensionCount);