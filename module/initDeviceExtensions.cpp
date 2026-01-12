#include "initDeviceExtensions.h"

DeviceExtensionList initDeviceExtensions(void) {
  static const char *requiredExtensions[] = {
      VK_KHR_SWAPCHAIN_EXTENSION_NAME, VK_KHR_SPIRV_1_4_EXTENSION_NAME,
      VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME,
      VK_KHR_CREATE_RENDERPASS_2_EXTENSION_NAME};

  DeviceExtensionList list;
  list.names = requiredExtensions;
  list.count = sizeof(requiredExtensions) / sizeof(requiredExtensions[0]);
  return list;
}