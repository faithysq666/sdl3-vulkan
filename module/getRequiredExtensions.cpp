#include "getRequiredExtensions.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

#include <stdio.h>
#include <vulkan/vulkan.h>

ExtensionList getRequiredExtensions(void) {
  Uint32 extCount = 0;
  const char *const *sdlExts = SDL_Vulkan_GetInstanceExtensions(&extCount);

  uint32_t requestedCount = extCount + (ENABLE_VALIDATION_LAYERS ? 1 : 0);
  const char **requested =
      (const char **)malloc(sizeof(const char *) * requestedCount);

  for (Uint32 i = 0; i < extCount; i++) {
    requested[i] = sdlExts[i];
  }
  if (ENABLE_VALIDATION_LAYERS) {
    requested[extCount] = VK_EXT_DEBUG_UTILS_EXTENSION_NAME;
  }

  // 🔍 查询Vulkan支持的扩展
  uint32_t availableCount = 0;
  vkEnumerateInstanceExtensionProperties(NULL, &availableCount, NULL);

  VkExtensionProperties *availableExts = (VkExtensionProperties *)malloc(
      sizeof(VkExtensionProperties) * availableCount);
  vkEnumerateInstanceExtensionProperties(NULL, &availableCount, availableExts);

  // 过滤，只保留支持的扩展
  const char **supported =
      (const char **)malloc(sizeof(const char *) * requestedCount);
  uint32_t supportedCount = 0;

  for (uint32_t i = 0; i < requestedCount; i++) {
    const char *req = requested[i];
    int found = 0;
    for (uint32_t j = 0; j < availableCount; j++) {
      if (strcmp(req, availableExts[j].extensionName) == 0) {
        found = 1;
        break;
      }
    }
    if (found) {
      supported[supportedCount++] = req;
    } else {
      fprintf(stderr, "Required extension not supported: %s\n", req);
    }
  }

  free(requested);
  free(availableExts);

  ExtensionList list = {supported, supportedCount};
  return list;
}

void destroyExtensionList(ExtensionList *list) {
  if (list && list->names) {
    free(list->names);
    list->names = NULL;
    list->count = 0;
  }
}
