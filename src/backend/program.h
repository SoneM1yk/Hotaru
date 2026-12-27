#pragma once

#include <cstdint>
#include <span>
#include <vector>

#include <Eigen/Core>

#include <hotaru/result.h>

namespace hotaru {

enum class ShaderStage
{
    VERTEX = 0x01,
    FRAGMENT = 0x02,
    COMPUTE = 0x04,
};

enum class UniformType
{
    BLOCK,
    FLOAT,
};

class Program
{
public:
    struct UniformItem
    {
        uint32_t group;
        uint32_t binding;
        UniformType type;
    };

    virtual ~Program() = default;

    virtual Status SetShader(ShaderStage stage, 
        std::span<const uint8_t> source) = 0;

    virtual std::vector<UniformItem> Layout() = 0;
};

} // namespace hotaru
