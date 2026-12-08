#include "Image.hpp"

auto Image::view() -> ImageView {
    return ImageView {
        .data = data,
        .layout = layout,
    };
}