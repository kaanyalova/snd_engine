#pragma once

#include <cstdint>
#include <span>

struct BufferAttachment {
    int64_t id;
    std::span<uint8_t> data;
    bool persistently_mapped;
};