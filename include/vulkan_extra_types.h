#ifndef VULKAN_EXTRA_TYPES_H
#define VULKAN_EXTRA_TYPES_H

#include <stdint.h>
#include <vulkan/vulkan.h>

typedef struct {
  const char **names;
  uint32_t count;
} ExtensionList;

typedef struct {
  const char **layers;
  uint32_t count;
} ValidationLayerList;

typedef struct {
  const char **names; // 扩展名数组
  uint32_t count;     // 扩展数量
} DeviceExtensionList;

typedef struct {
  VkDevice device;
  VkQueue Queue;
} DeviceAndQueue;

typedef struct {
  VkSwapchainKHR swapChain;
  VkFormat imageFormat;
  VkExtent2D extent;

  uint32_t imageCount;
  VkImage *images;
  VkImageView *imageViews;
} SwapChainState;

typedef struct {
  char *data;
  size_t size;
} FileBuffer;

typedef struct PipelineState {
    VkPipelineLayout layout;
    VkPipeline       pipeline;
} PipelineState;

#endif // VULKAN_EXTRA_TYPES_H