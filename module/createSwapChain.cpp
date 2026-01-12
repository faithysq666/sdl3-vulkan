#include "createSwapChain.h"

#include <stdio.h>

uint32_t
chooseSwapChainImageCount(const VkSurfaceCapabilitiesKHR *capabilities) {
  // Vulkan 要求至少 minImageCount
  uint32_t imageCount = capabilities->minImageCount + 1;

  // 如果超过最大值，就裁剪到最大值
  if (capabilities->maxImageCount > 0 &&
      imageCount > capabilities->maxImageCount) {
    imageCount = capabilities->maxImageCount;
  }
  return imageCount;
}

VkSurfaceFormatKHR
chooseSwapSurfaceFormat(const VkSurfaceFormatKHR *availableFormats,
                        uint32_t formatCount) {
  for (uint32_t i = 0; i < formatCount; i++) {
    if (availableFormats[i].format == VK_FORMAT_B8G8R8A8_SRGB &&
        availableFormats[i].colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
      return availableFormats[i];
    }
  }
  // 如果没有理想的，就返回第一个
  return availableFormats[0];
}

VkPresentModeKHR
chooseSwapPresentMode(const VkPresentModeKHR *availablePresentModes,
                      uint32_t presentModeCount) {
  for (uint32_t i = 0; i < presentModeCount; i++) {
    if (availablePresentModes[i] == VK_PRESENT_MODE_MAILBOX_KHR) {
      return VK_PRESENT_MODE_MAILBOX_KHR; // 三重缓冲，低延迟
    }
  }
  // 默认回退到 FIFO（所有设备都支持）
  return VK_PRESENT_MODE_FIFO_KHR;
}

VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR *capabilities,
                            SDL_Window *window) {
  if (capabilities->currentExtent.width != UINT32_MAX) {
    // 驱动已经固定了大小，直接返回
    return capabilities->currentExtent;
  } else {
    int width, height;
    SDL_GetWindowSizeInPixels(window, &width, &height);

    VkExtent2D actualExtent = {.width = (uint32_t)width,
                               .height = (uint32_t)height};

    // 裁剪到合法范围
    if (actualExtent.width < capabilities->minImageExtent.width)
      actualExtent.width = capabilities->minImageExtent.width;
    if (actualExtent.width > capabilities->maxImageExtent.width)
      actualExtent.width = capabilities->maxImageExtent.width;

    if (actualExtent.height < capabilities->minImageExtent.height)
      actualExtent.height = capabilities->minImageExtent.height;
    if (actualExtent.height > capabilities->maxImageExtent.height)
      actualExtent.height = capabilities->maxImageExtent.height;

    return actualExtent;
  }
}

SwapChainState createSwapChain(VkPhysicalDevice physicalDevice, VkDevice device,
                               VkSurfaceKHR surface, SDL_Window *window) {
  VkSurfaceCapabilitiesKHR surfaceCapabilities;
  vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physicalDevice, surface,
                                            &surfaceCapabilities);

  // 选择 extent、格式、present mode
  VkExtent2D swapChainExtent = chooseSwapExtent(&surfaceCapabilities, window);

  uint32_t formatCount;
  vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice, surface, &formatCount,
                                       NULL);
  VkSurfaceFormatKHR *formats =
      (VkSurfaceFormatKHR *)malloc(sizeof(VkSurfaceFormatKHR) * formatCount);

  vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice, surface, &formatCount,
                                       formats);
  VkSurfaceFormatKHR swapChainFormat =
      chooseSwapSurfaceFormat(formats, formatCount);
  free(formats);

  uint32_t presentModeCount;
  vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice, surface,
                                            &presentModeCount, NULL);
  VkPresentModeKHR *presentModes =
      (VkPresentModeKHR *)malloc(sizeof(VkPresentModeKHR) * presentModeCount);
  vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice, surface,
                                            &presentModeCount, presentModes);
  VkPresentModeKHR presentMode =
      chooseSwapPresentMode(presentModes, presentModeCount);
  free(presentModes);

  uint32_t imageCount = chooseSwapChainImageCount(&surfaceCapabilities);

  VkSwapchainCreateInfoKHR swapChainCreateInfo = {
      .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
      .surface = surface,
      .minImageCount = imageCount,
      .imageFormat = swapChainFormat.format,
      .imageColorSpace = swapChainFormat.colorSpace,
      .imageExtent = swapChainExtent,
      .imageArrayLayers = 1,
      .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
      .imageSharingMode = VK_SHARING_MODE_EXCLUSIVE,
      .preTransform = surfaceCapabilities.currentTransform,
      .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
      .presentMode = presentMode,
      .clipped = VK_TRUE,
      .oldSwapchain = VK_NULL_HANDLE};

  SwapChainState state = {0};
  if (vkCreateSwapchainKHR(device, &swapChainCreateInfo, NULL,
                           &state.swapChain) != VK_SUCCESS) {
    fprintf(stderr, "failed to create swap chain!\n");
    exit(1);
  }

  // 获取交换链图像
  vkGetSwapchainImagesKHR(device, state.swapChain, &state.imageCount, NULL);
  state.images = (VkImage *)malloc(sizeof(VkImage) * state.imageCount);
  vkGetSwapchainImagesKHR(device, state.swapChain, &state.imageCount,
                          state.images);

  // 创建 imageViews
  state.imageViews =
      (VkImageView *)malloc(sizeof(VkImageView) * state.imageCount);
  for (uint32_t i = 0; i < state.imageCount; i++) {
    VkImageViewCreateInfo viewInfo = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .image = state.images[i],
        .viewType = VK_IMAGE_VIEW_TYPE_2D,
        .format = swapChainFormat.format,
        .components = {VK_COMPONENT_SWIZZLE_IDENTITY,
                       VK_COMPONENT_SWIZZLE_IDENTITY,
                       VK_COMPONENT_SWIZZLE_IDENTITY,
                       VK_COMPONENT_SWIZZLE_IDENTITY},
        .subresourceRange = {.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                             .baseMipLevel = 0,
                             .levelCount = 1,
                             .baseArrayLayer = 0,
                             .layerCount = 1}};

    if (vkCreateImageView(device, &viewInfo, NULL, &state.imageViews[i]) !=
        VK_SUCCESS) {
      fprintf(stderr, "failed to create image views!\n");
      exit(1);
    }
  }

  // 保存格式和 extent
  state.imageFormat = swapChainFormat.format;
  state.extent = swapChainExtent;

  return state;
}

void destroySwapChain(VkDevice device, SwapChainState *state) {
  // 销毁 imageViews
  for (uint32_t i = 0; i < state->imageCount; i++) {
    vkDestroyImageView(device, state->imageViews[i], NULL);
  }
  free(state->imageViews);

  // 释放 images 数组（VkImage 本身由 swapchain 管理）
  free(state->images);

  // 销毁 swapchain
  vkDestroySwapchainKHR(device, state->swapChain, NULL);
}
