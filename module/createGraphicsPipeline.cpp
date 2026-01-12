#include "createGraphicsPipeline.h"

#include <stdio.h>
#include <stdlib.h>

FileBuffer readFile(const char *filename) {
  FileBuffer fb = {NULL, 0};
  FILE *file = fopen(filename, "rb");
  if (!file)
    return fb;

  fseek(file, 0, SEEK_END);
  fb.size = ftell(file);
  rewind(file);

  fb.data = (char *)malloc(fb.size);
  if (!fb.data) {
    fclose(file);
    return fb;
  }

  fread(fb.data, 1, fb.size, file);
  fclose(file);
  return fb;
}

VkShaderModule createShaderModule(VkDevice device, const char *code,
                                  size_t codeSize) {
  VkShaderModule shaderModule = VK_NULL_HANDLE;
  VkShaderModuleCreateInfo createInfo;
  createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
  createInfo.pNext = NULL;
  createInfo.flags = 0;
  createInfo.codeSize = codeSize;
  createInfo.pCode = (const uint32_t *)code;
  if (vkCreateShaderModule(device, &createInfo, NULL, &shaderModule) !=
      VK_SUCCESS) {
    fprintf(stderr, "failed to create shader module\n");
    return VK_NULL_HANDLE;
  }
  return shaderModule;
}

// 创建管线
PipelineState createGraphicsPipeline(VkDevice device,
                                     VkFormat swapChainSurfaceFormat) {
  PipelineState state = {VK_NULL_HANDLE, VK_NULL_HANDLE};

  // 读取着色器文件
  FileBuffer fb = readFile("shaders/slang.spv");
  if (!fb.data)
    return state;

  VkShaderModule shaderModule = createShaderModule(device, fb.data, fb.size);
  free(fb.data);
  if (shaderModule == VK_NULL_HANDLE)
    return state;

  // 着色器阶段
  VkPipelineShaderStageCreateInfo vertShaderStageInfo = {};
  vertShaderStageInfo.sType =
      VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
  vertShaderStageInfo.stage = VK_SHADER_STAGE_VERTEX_BIT;
  vertShaderStageInfo.module = shaderModule;
  vertShaderStageInfo.pName = "vertMain";

  VkPipelineShaderStageCreateInfo fragShaderStageInfo = {};
  fragShaderStageInfo.sType =
      VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
  fragShaderStageInfo.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
  fragShaderStageInfo.module = shaderModule;
  fragShaderStageInfo.pName = "fragMain";

  VkPipelineShaderStageCreateInfo shaderStages[] = {vertShaderStageInfo,
                                                    fragShaderStageInfo};

  // 固定功能阶段配置（简化版）
  VkPipelineVertexInputStateCreateInfo vertexInputInfo = {
      VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
  VkPipelineInputAssemblyStateCreateInfo inputAssembly = {
      VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
  inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;

  VkPipelineViewportStateCreateInfo viewportState = {
      VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
  viewportState.viewportCount = 1;
  viewportState.scissorCount = 1;

  VkPipelineRasterizationStateCreateInfo rasterizer = {
      VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
  rasterizer.polygonMode = VK_POLYGON_MODE_FILL;
  rasterizer.cullMode = VK_CULL_MODE_BACK_BIT;
  rasterizer.frontFace = VK_FRONT_FACE_CLOCKWISE;
  rasterizer.lineWidth = 1.0f;

  VkPipelineMultisampleStateCreateInfo multisampling = {
      VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
  multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

  VkPipelineColorBlendAttachmentState colorBlendAttachment = {};
  colorBlendAttachment.colorWriteMask =
      VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
      VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;

  VkPipelineColorBlendStateCreateInfo colorBlending = {
      VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
  colorBlending.attachmentCount = 1;
  colorBlending.pAttachments = &colorBlendAttachment;

  VkDynamicState dynamicStates[] = {VK_DYNAMIC_STATE_VIEWPORT,
                                    VK_DYNAMIC_STATE_SCISSOR};
  VkPipelineDynamicStateCreateInfo dynamicState = {
      VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
  dynamicState.dynamicStateCount = 2;
  dynamicState.pDynamicStates = dynamicStates;

  // 管线布局
  VkPipelineLayoutCreateInfo pipelineLayoutInfo = {
      VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
  if (vkCreatePipelineLayout(device, &pipelineLayoutInfo, NULL,
                             &state.layout) != VK_SUCCESS) {
    fprintf(stderr, "failed to create pipeline layout\n");
    vkDestroyShaderModule(device, shaderModule, NULL);
    return state;
  }

  // 动态渲染扩展
  VkPipelineRenderingCreateInfo renderingInfo = {
      VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
  renderingInfo.colorAttachmentCount = 1;
  renderingInfo.pColorAttachmentFormats = &swapChainSurfaceFormat;

  VkGraphicsPipelineCreateInfo pipelineInfo = {
      VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
  pipelineInfo.stageCount = 2;
  pipelineInfo.pStages = shaderStages;
  pipelineInfo.pVertexInputState = &vertexInputInfo;
  pipelineInfo.pInputAssemblyState = &inputAssembly;
  pipelineInfo.pViewportState = &viewportState;
  pipelineInfo.pRasterizationState = &rasterizer;
  pipelineInfo.pMultisampleState = &multisampling;
  pipelineInfo.pColorBlendState = &colorBlending;
  pipelineInfo.pDynamicState = &dynamicState;
  pipelineInfo.layout = state.layout;
  pipelineInfo.renderPass = VK_NULL_HANDLE; // 使用 dynamic rendering
  pipelineInfo.pNext = &renderingInfo;

  if (vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pipelineInfo, NULL,
                                &state.pipeline) != VK_SUCCESS) {
    fprintf(stderr, "failed to create graphics pipeline\n");
    vkDestroyPipelineLayout(device, state.layout, NULL);
    state.layout = VK_NULL_HANDLE;
  }

  // ShaderModule用完销毁
  vkDestroyShaderModule(device, shaderModule, NULL);

  return state;
}


void destroyPipeline(VkDevice device, PipelineState* state) {
    if (state->pipeline != VK_NULL_HANDLE) {
        vkDestroyPipeline(device, state->pipeline, NULL);
        state->pipeline = VK_NULL_HANDLE;
    }
    if (state->layout != VK_NULL_HANDLE) {
        vkDestroyPipelineLayout(device, state->layout, NULL);
        state->layout = VK_NULL_HANDLE;
    }
}
