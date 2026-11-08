#pragma once

#include <span>
#include <cstdint>

namespace hotaru {

struct Vertex 
{
    float position[3];
};

class Mesh 
{
public:
    virtual void SetVertexBuffer(std::span<const Vertex> data) = 0;
    virtual void SetIndices(std::span<const uint32_t> data) = 0;
    
};

}