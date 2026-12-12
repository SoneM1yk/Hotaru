#pragma once

#include <hotaru/mesh.h>
#include "handle.h"

#include <string>

namespace hotaru {

class Buffer;
class ResourceManager;

class StaticMeshImpl: public StaticMesh 
{
public:
    StaticMeshImpl(ResourceManager* res_manager);
    virtual ~StaticMeshImpl();

    virtual void SetVertexBuffer(std::span<const Vertex> data) override;
    virtual void SetIndexBuffer(std::span<const uint32_t> data) override;
    
    Buffer* GetVertexBuffer() const;
    Buffer* GetIndexBuffer() const;

    [[nodiscard]] uint32_t VertexCount() const noexcept;
    [[nodiscard]] uint32_t IndexCount() const noexcept;

    void SetName(std::string_view name);
    virtual std::string Name() const override;

private:
    std::string name_;
    ResourceManager* res_manager_;
    Handle<Buffer> vertex_buf_;
    Handle<Buffer> index_buf_;
    uint32_t vertex_count_ = 0;
    uint32_t index_count_ = 0;
};

}