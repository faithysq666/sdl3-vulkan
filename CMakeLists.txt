cmake_minimum_required(VERSION 3.10.0)
project(
  sdl3-vulkan
  VERSION 0.1.0
  LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_definitions(-D_CRT_SECURE_NO_WARNINGS)

function(add_slang_shader_target TARGET)
  # 解析参数:必须指定SOURCES和OUTPUT_DIR
  cmake_parse_arguments(SHADER "" "OUTPUT_DIR" "SOURCES" ${ARGN})

  if(NOT SHADER_SOURCES)
    message(FATAL_ERROR "add_slang_shader_target: 必须指定 SOURCES 参数")
  endif()

  if(NOT SHADER_OUTPUT_DIR)
    set(SHADER_OUTPUT_DIR ${CMAKE_BINARY_DIR}/shaders) # 默认输出到 build/shaders
  endif()

  # 确保输出目录存在
  add_custom_command(
    OUTPUT ${SHADER_OUTPUT_DIR} COMMAND ${CMAKE_COMMAND} -E make_directory
                                        ${SHADER_OUTPUT_DIR})

  set(ENTRY_POINTS -entry vertMain -entry fragMain)

  # 针对每个源文件生成一个.spv
  set(SPV_FILES "")
  foreach(src ${SHADER_SOURCES})
    get_filename_component(fname ${src} NAME_WE)
    set(spv_file ${SHADER_OUTPUT_DIR}/${fname}.spv)

    add_custom_command(
      OUTPUT ${spv_file}
      COMMAND
        ${SLANGC_EXECUTABLE} ${src} -target spirv -profile spirv_1_4
        -emit-spirv-directly -fvk-use-entrypoint-name ${ENTRY_POINTS} -o
        ${spv_file}
      DEPENDS ${src}
      WORKING_DIRECTORY ${SHADER_OUTPUT_DIR}
      COMMENT "Compiling Slang Shader ${src}"
      VERBATIM)
    list(APPEND SPV_FILES ${spv_file})
  endforeach()

  # 定义target，依赖所有生成的spv文件
  add_custom_target(${TARGET} DEPENDS ${SPV_FILES})
endfunction()

set(CMAKE_PREFIX_PATH "C:/Users/faith/Portable/ExternalLibs/SDL3/cmake")

find_package(SDL3 REQUIRED CONFIG)
find_package(Vulkan REQUIRED)
add_subdirectory(external/glm)

set(SOURCES
    module/getRequiredExtensions.cpp
    module/getValidationLayers.cpp
    module/createVulkanInstance.cpp
    module/setupDebugMessenger.cpp
    module/initDeviceExtensions.cpp
    module/pickPhysicalDevice.c
    module/createLogicalDevice.cpp
    module/createSwapChain.cpp
    module/createGraphicsPipeline.cpp
    main.cpp)

add_executable(sdl3-vulkan ${SOURCES})

set(SLANGC_EXECUTABLE "C:/VulkanSDK/1.4.335.0/Bin/slangc.exe")
add_slang_shader_target(
  Shaders SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/shaders/shader.slang OUTPUT_DIR
  ${CMAKE_BINARY_DIR}/shaders)

add_dependencies(sdl3-vulkan Shaders)

target_include_directories(sdl3-vulkan PRIVATE ${CMAKE_SOURCE_DIR}/include)

target_link_libraries(sdl3-vulkan PRIVATE glm::glm Vulkan::Vulkan SDL3::SDL3)
