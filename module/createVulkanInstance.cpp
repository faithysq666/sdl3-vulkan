#include "createVulkanInstance.h"
#include "getRequiredExtensions.h"
#include "getValidationLayers.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>
#include <stdio.h>

VkInstance createVulkanInstance(void) {
  VkApplicationInfo appInfo = {.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
                               .pApplicationName = "sdl3-vulkan",
                               .applicationVersion = VK_MAKE_VERSION(1, 0, 0),
                               .pEngineName = "No Engine",
                               .engineVersion = VK_MAKE_VERSION(1, 0, 0),
                               .apiVersion = VK_API_VERSION_1_3};

  // 获取扩展
  ExtensionList exts = getRequiredExtensions();

  // 获取验证层
  ValidationLayerList vl = getValidationLayers();

  VkInstanceCreateInfo createInfo = {.sType =
                                         VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
                                     .pNext = NULL,
                                     .flags = 0,
                                     .pApplicationInfo = &appInfo,
                                     .enabledLayerCount = vl.count,
                                     .ppEnabledLayerNames = vl.layers,
                                     .enabledExtensionCount = exts.count,
                                     .ppEnabledExtensionNames = exts.names};

  VkInstance instance;
  if (vkCreateInstance(&createInfo, NULL, &instance) != VK_SUCCESS) {
    SDL_Log("Failed to create Vulkan instance");
    destroyExtensionList(&exts);
    destroyValidationLayerList(&vl);
    return VK_NULL_HANDLE;
  }

  destroyExtensionList(&exts);
  destroyValidationLayerList(&vl);

  return instance;
}
