#pragma once

#define VULKAN_HPP_CXX_MODULE_EXPERIMENTAL_WARNING
#include <vulkan/vulkan.hpp>

#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <span>
#include <array>
#include <functional>
#include <deque>
#include <chrono>
#include <thread>
#include <fstream>

#include <vulkan/vulkan_core.h> 
#include <vulkan/vk_enum_string_helper.h>
#include <VulkanMemoryAllocator/vk_mem_alloc.hpp>

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

#include <spdlog/spdlog.h>

#include <glm/glm.hpp>
#include <glm/mat4x4.hpp>
#include <glm/vec4.hpp>

#include <VkBoot/VkBootstrap.h>

#include <imgui/imgui.h>
#include <imgui/imgui_impl_sdl3.h>
#include <imgui/imgui_impl_vulkan.h>

#define VK_CHECK(x)                                                             \
    do {                                                                        \
        VkResult err = x;                                                       \
        if (err) {                                                              \
             spdlog::error("Detected Vulkan error: {}", string_VkResult(err));  \
            abort();                                                            \
        }                                                                       \
    } while (0)

#define SDL_MAIN_CALL

#if defined(_DEBUG)
    #define GAMEVK_DEBUG_MODE 1
#else 
    #define GAMEVK_DEBUG_MODE 0
#endif

using namespace glm;

namespace GameVK {
    class Vulkan03Engine;
    inline Vulkan03Engine* loaded_engine = nullptr;   // OK in a header
    constexpr unsigned int FRAME_OVERLAP = 2;
}
