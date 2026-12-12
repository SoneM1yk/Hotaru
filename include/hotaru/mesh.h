#pragma once

#include <span>
#include <cstdint>
#include <string>

namespace hotaru {

struct Vertex 
{
    float position[3];
};

class StaticMesh 
{
public:
    virtual ~StaticMesh() {}
    virtual void SetVertexBuffer(std::span<const Vertex> data) = 0;
    virtual void SetIndexBuffer(std::span<const uint32_t> data) = 0;
    virtual std::string Name() const = 0;
};

}