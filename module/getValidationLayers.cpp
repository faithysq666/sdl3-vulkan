#include "getValidationLayers.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <vulkan/vulkan.h>

ValidationLayerList getValidationLayers(void) {
  // 需要的验证层
  static const char *requested[] = {"VK_LAYER_KHRONOS_validation"};
  uint32_t requestedCount = 1;

  // 查询 Vulkan 支持的层
  uint32_t availableCount = 0;
  vkEnumerateInstanceLayerProperties(&availableCount, NULL);

  VkLayerProperties *availableLayers =
      (VkLayerProperties *)malloc(sizeof(VkLayerProperties) * availableCount);

  vkEnumerateInstanceLayerProperties(&availableCount, availableLayers);

  // 分配返回数组（最多 requestedCount 个）
  const char **supported =
      (const char **)malloc(sizeof(const char *) * requestedCount);

  uint32_t supportedCount = 0;

  for (uint32_t i = 0; i < requestedCount; i++) {
    const char *req = requested[i];
    int found = 0;
    for (uint32_t j = 0; j < availableCount; j++) {
      if (strcmp(req, availableLayers[j].layerName) == 0) {
        found = 1;
        break;
      }
    }
    if (found) {
      supported[supportedCount++] = req;
    } else {
      fprintf(stderr, "Validation layer not supported: %s\n", req);
    }
  }

  free(availableLayers);

  ValidationLayerList list = {supported, supportedCount};
  return list;
}

void destroyValidationLayerList(ValidationLayerList *list) {
  if (list && list->layers) {
    free(list->layers);
    list->layers = NULL;
    list->count = 0;
  }
}
