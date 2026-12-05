#pragma once
#include <vulkan/vulkan.hpp>

struct ColorAttachment {
    uint64_t id = 0;
    uint32_t width = 0.0f;
    uint32_t height = 0.0f;
    vk::Format format = vk::Format::eUndefined;
};
