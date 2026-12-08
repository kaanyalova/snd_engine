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

struct ImageLayout {
    uint32_t width = 0;
    uint32_t height = 0;
    vk::Format format = vk::Format::eUndefined;
};

// just like an image but does not own the data
struct ImageView {
    std::span<const uint8_t> data = {};
    ImageLayout layout = {};
};

struct Image {
    ImageLayout layout = {};
    std::vector<uint8_t> data = {};

    auto view() -> ImageView;
};
