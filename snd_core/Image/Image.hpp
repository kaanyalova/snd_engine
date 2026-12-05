#pragma once

#include <cstdint>
#include <span>
#include <vector>
#include <vulkan/vulkan.hpp>

enum class ImageFormat : uint8_t {
    Undefined,
    Rgba8,
    Rgb8,
};

// just like an image but does not own the data
struct ImageView {
    uint32_t width = 0;
    uint32_t height = 0;
    std::span<const uint8_t> data = {};
    vk::Format format = vk::Format::eUndefined;
};

struct Image {
    uint32_t width = 0;
    uint32_t height = 0;
    std::vector<uint8_t> data = {};
    vk::Format format = vk::Format::eUndefined;

    auto view() -> ImageView;
};
