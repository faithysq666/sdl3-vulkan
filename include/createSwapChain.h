#pragma once

#include <SDL3/SDL.h>
#include <stdint.h>
#include <vulkan/vulkan.h>

#include "vulkan_extra_types.h"

SwapChainState createSwapChain(VkPhysicalDevice physicalDevice, VkDevice device,
                               VkSurfaceKHR surface, SDL_Window *window);

void destroySwapChain(VkDevice device, SwapChainState *state);

uint32_t
chooseSwapChainImageCount(const VkSurfaceCapabilitiesKHR *capabilities);

VkSurfaceFormatKHR
chooseSwapSurfaceFormat(const VkSurfaceFormatKHR *availableFormats,
                        uint32_t formatCount);
VkPresentModeKHR
chooseSwapPresentMode(const VkPresentModeKHR *availablePresentModes,
                      uint32_t presentModeCount);

VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR *capabilities,
                            SDL_Window *window);
