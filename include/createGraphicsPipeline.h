#pragma once

#include "vulkan_extra_types.h"

FileBuffer readFile(const char *filename);

VkShaderModule createShaderModule(VkDevice device, const char *code,
                                  size_t codeSize);

PipelineState createGraphicsPipeline(VkDevice device,
                                     VkFormat swapChainSurfaceFormat);

void destroyPipeline(VkDevice device, PipelineState* state);