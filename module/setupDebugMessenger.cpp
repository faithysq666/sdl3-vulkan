#include "setupDebugMessenger.h"
#include <stdio.h>

VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(
    VkDebugUtilsMessageSeverityFlagBitsEXT severity,
    VkDebugUtilsMessageTypeFlagsEXT type,
    const VkDebugUtilsMessengerCallbackDataEXT *callbackData, void *userData) {

  fprintf(stderr, "Validation layer: %s\n", callbackData->pMessage);
  return VK_FALSE;
}

VkDebugUtilsMessengerEXT setupDebugMessenger(VkInstance instance) {
  VkDebugUtilsMessengerEXT debugMessenger = VK_NULL_HANDLE;

  VkDebugUtilsMessengerCreateInfoEXT createInfo = {
      .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT,
      .pNext = NULL,
      .flags = 0,
      .messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
                         VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
                         VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT,
      .messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
                     VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
                     VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT,
      .pfnUserCallback = debugCallback,
      .pUserData = NULL};

  PFN_vkCreateDebugUtilsMessengerEXT createFunc =
      (PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(
          instance, "vkCreateDebugUtilsMessengerEXT");

  if (createFunc != NULL) {
    if (createFunc(instance, &createInfo, NULL, &debugMessenger) !=
        VK_SUCCESS) {
      fprintf(stderr, "Failed to set up debug messenger!\n");
      debugMessenger = VK_NULL_HANDLE;
    }
  }
  return debugMessenger;
}

void destroyDebugMessenger(VkInstance instance,
                           VkDebugUtilsMessengerEXT debugMessenger) {
  PFN_vkDestroyDebugUtilsMessengerEXT destroyFunc =
      (PFN_vkDestroyDebugUtilsMessengerEXT)vkGetInstanceProcAddr(
          instance, "vkDestroyDebugUtilsMessengerEXT");

  if (destroyFunc != NULL && debugMessenger != VK_NULL_HANDLE) {
    destroyFunc(instance, debugMessenger, NULL);
  }
}
