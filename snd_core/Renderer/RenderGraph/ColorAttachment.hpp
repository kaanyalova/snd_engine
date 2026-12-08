#pragma once
#include <vulkan/vulkan.hpp>

#include "snd_core/Image/Image.hpp"

struct ColorAttachment {
    uint64_t id = 0;
    ImageLayout layout = {};
};
