#pragma once

#include <cstdint>

namespace hotaru {

template<typename T>
class Handle
{
public:
    static constexpr uint32_t kInvalidSlot = UINT32_MAX;

    constexpr Handle() noexcept = default;

    constexpr Handle(uint32_t slot, uint32_t generation) noexcept
        : slot_(slot)
        , generation_(generation)
    {}

    [[nodiscard]] constexpr uint32_t Slot() const noexcept
    {
        return slot_;
    }

    [[nodiscard]] constexpr uint32_t Generation() const noexcept
    {
        return generation_;
    }

    [[nodiscard]] constexpr bool IsValid() const noexcept
    {
        return slot_ != kInvalidSlot;
    }

    constexpr explicit operator bool() const noexcept
    {
        return IsValid();
    }

    friend constexpr bool operator==(
        Handle lhs, Handle rhs) noexcept = default;

private:
    uint32_t slot_ = kInvalidSlot;
    uint32_t generation_ = 0;
};

}
