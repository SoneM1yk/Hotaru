#pragma once

#include "frame.h"
#include "program.h"

#include <hotaru/config.h>
#include <hotaru/result.h>

#include <span>

namespace hotaru {

enum class PipelineKind
{
    Graphics,
    Compute,
};

enum class DescriptorType
{
    UniformBuffer,
};

struct DescriptorBindingDesc
{
    uint32_t binding = 0;
    DescriptorType type = DescriptorType::UniformBuffer;
    uint32_t count = 1;
    uint32_t stages = 0;
};

struct PipelineDesc
{
    PipelineKind kind = PipelineKind::Graphics;
    const Program* program = nullptr;
    ColorFormat color_format = ColorFormat::UNDEFINED;
    std::span<const DescriptorBindingDesc> descriptor_bindings;
};

class Pipeline
{
public:
    virtual ~Pipeline() = default;

    virtual RenderBackend Backend() const noexcept = 0;
    virtual PipelineKind Kind() const noexcept = 0;
};

} // namespace hotaru
