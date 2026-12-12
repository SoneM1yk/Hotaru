#include "mesh.h"

#include "resource_manager.h"

#include <spdlog/spdlog.h>

namespace hotaru {

StaticMeshImpl::StaticMeshImpl(ResourceManager* res_manager):
    res_manager_(res_manager)
{}

StaticMeshImpl::~StaticMeshImpl()
{
    if (res_manager_->DestroyBuffer(vertex_buf_)) {
        SPDLOG_INFO("Vertex buffer of {} destroyed!", Name());
    }

    if (res_manager_->DestroyBuffer(index_buf_)) {
        SPDLOG_INFO("Index buffer of {} destroyed!", Name());
    }
}

void StaticMeshImpl::SetVertexBuffer(std::span<const Vertex> data)
{
    BufferDesc desc {
        .usage = BufferUsage::VERTEX,
        .data = std::as_bytes(data)
    };

    auto result = res_manager_->CreateBuffer(desc);
    if (!result) {
        SPDLOG_ERROR("Mesh {} set vertex buffer failed: {}",
            Name(), result.error().message);
        return;
    }

    if (vertex_buf_.IsValid()) {
        (void)res_manager_->DestroyBuffer(vertex_buf_);
    }
    vertex_buf_ = result.value();
    vertex_count_ = static_cast<uint32_t>(data.size());
}

void StaticMeshImpl::SetIndexBuffer(std::span<const uint32_t> data)
{
    BufferDesc desc {
        .usage = BufferUsage::INDEX,
        .data = std::as_bytes(data)
    };

    auto result = res_manager_->CreateBuffer(desc);
    if (!result) {
        SPDLOG_ERROR("Mesh {} set index buffer failed: {}",
            Name(), result.error().message);
        return;
    }

    if (index_buf_.IsValid()) {
        (void)res_manager_->DestroyBuffer(index_buf_);
    }
    index_buf_ = result.value();
    index_count_ = static_cast<uint32_t>(data.size());
}

Buffer* StaticMeshImpl::GetVertexBuffer() const
{
    return res_manager_->GetBuffer(vertex_buf_);
}

Buffer* StaticMeshImpl::GetIndexBuffer() const
{
    return res_manager_->GetBuffer(index_buf_);
}

uint32_t StaticMeshImpl::VertexCount() const noexcept
{
    return vertex_count_;
}

uint32_t StaticMeshImpl::IndexCount() const noexcept
{
    return index_count_;
}

void StaticMeshImpl::SetName(std::string_view name)
{
    name_ = name;
}

std::string StaticMeshImpl::Name() const
{
    return name_;
}

}