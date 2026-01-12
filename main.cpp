#include "createSwapChain.h"
#include <cstddef>
#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_vulkan.h>

#include <vulkan/vulkan.h>

#include <stdlib.h>

#include "createGraphicsPipeline.h"
#include "createLogicalDevice.h"
#include "createVulkanInstance.h"
#include "initDeviceExtensions.h"
#include "pickPhysicalDevice.h"
#include "setupDebugMessenger.h"
#include "vulkan_extra_types.h"

typedef struct {
  SDL_Window *window;

  VkInstance instance;
  VkSurfaceKHR surface;
  VkDebugUtilsMessengerEXT debugMessenger;
  VkPhysicalDevice physicalDevice;
  DeviceExtensionList deviceExtensions;

  VkDevice device;
  VkQueue Queue;

  SwapChainState swapchainState;

  PipelineState pipelineState;

} AppState;

const uint32_t WIDTH = 800;
const uint32_t HEIGHT = 600;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
  SDL_SetAppMetadata("sdl3-vulkan", "1.0", "com.example.sdl3-vulkan");

  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  SDL_Window *window =
      SDL_CreateWindow("sdl3-vulkan", WIDTH, HEIGHT, SDL_WINDOW_VULKAN);
  if (!window) {
    SDL_Log("Couldn't create window: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  VkInstance instance = createVulkanInstance();
  if (instance == VK_NULL_HANDLE) {
    SDL_DestroyWindow(window);
    return SDL_APP_FAILURE;
  }

  VkSurfaceKHR surface;
  if (!SDL_Vulkan_CreateSurface(window, instance, NULL, &surface)) {
    SDL_Log("Failed to create Vulkan surface: %s", SDL_GetError());
    vkDestroyInstance(instance, NULL);
    SDL_DestroyWindow(window);
    return SDL_APP_FAILURE;
  }

  AppState *state = (AppState *)malloc(sizeof(AppState));
  state->window = window;
  state->instance = instance;
  state->surface = surface;
  state->debugMessenger = setupDebugMessenger(state->instance);
  state->deviceExtensions = initDeviceExtensions();

  // 选择物理设备并挂到state
  state->physicalDevice = pickPhysicalDevice(state->instance, state->surface,
                                             state->deviceExtensions);
  if (state->physicalDevice == VK_NULL_HANDLE) {
    SDL_Log("Failed to pick a suitable physical device");
    vkDestroySurfaceKHR(instance, surface, NULL);
    vkDestroyInstance(instance, NULL);
    SDL_DestroyWindow(window);
    SDL_Quit();
    free(state);
    return SDL_APP_FAILURE;
  }

  DeviceAndQueue daq = createLogicalDevice(
      state->physicalDevice, state->surface, state->deviceExtensions.names,
      state->deviceExtensions.count);

  state->device = daq.device;
  state->Queue = daq.Queue;

  SwapChainState scs = createSwapChain(state->physicalDevice, state->device,
                                       state->surface, state->window);
  state->swapchainState = scs;

  state->pipelineState =
      createGraphicsPipeline(state->device, state->swapchainState.imageFormat);

  *appstate = state;
  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
  if (event->type == SDL_EVENT_QUIT) {
    return SDL_APP_SUCCESS;
  }
  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate) { return SDL_APP_CONTINUE; }

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
  AppState *state = (AppState *)appstate;

  // 确保设备空闲，避免资源还在使用
  vkDeviceWaitIdle(state->device);

  // 先销毁管线状态（pipeline + pipelineLayout）
  destroyPipeline(state->device, &state->pipelineState);

  // 先销毁交换链相关资源
  destroySwapChain(state->device, &state->swapchainState);

  // 再销毁 surface 和 debug messenger
  vkDestroySurfaceKHR(state->instance, state->surface, NULL);
  destroyDebugMessenger(state->instance, state->debugMessenger);

  // 销毁 device 和 instance
  vkDestroyDevice(state->device, NULL);
  vkDestroyInstance(state->instance, NULL);

  // SDL 窗口
  SDL_DestroyWindow(state->window);

  // 最后释放 AppState
  free(state);
}
