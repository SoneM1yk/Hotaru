#pragma once

#include <cstdint>
#include <span>

namespace hotaru {

enum class BufferUsage
{
    VERTEX,
    INDEX,
};

struct BufferDesc
{
    BufferUsage usage = BufferUsage::VERTEX;

    std::span<uint8_t> data;
};

class Buffer
{
public:
    virtual ~Buffer() = default;

    virtual BufferUsage Usage() const noexcept = 0;
};

}
