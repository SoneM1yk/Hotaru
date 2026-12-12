#pragma once

#include <span>
#include <cstdint>

namespace hotaru {

enum class BufferUsage
{
    VERTEX,
    INDEX,
};

struct BufferDesc
{
    BufferUsage usage = BufferUsage::VERTEX;

    std::span<const std::byte> data;
};

class Buffer
{
public:
    virtual ~Buffer() = default;

    virtual BufferUsage Usage() const noexcept = 0;
    virtual uint32_t Size() const noexcept = 0;
};

}
