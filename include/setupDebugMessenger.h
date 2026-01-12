#pragma once

#include <vulkan/vulkan.h>

VkDebugUtilsMessengerEXT setupDebugMessenger(VkInstance instance);

void destroyDebugMessenger(VkInstance instance,
                           VkDebugUtilsMessengerEXT debugMessenger);