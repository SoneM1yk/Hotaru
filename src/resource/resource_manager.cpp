#include "resource_manager.h"

#include "backend/driver.h"

#include <utility>

namespace hotaru {

ResourceManager::ResourceManager(Driver* driver):
    driver_(driver)
{}

Result<Handle<Buffer>> ResourceManager::CreateBuffer(
    const BufferDesc& desc)
{
    auto buffer = driver_->CreateBuffer(desc);
    if (!buffer) {
        return Failure(std::move(buffer.error()));
    }

    const Handle<Buffer> handle(next_slot_++, 0);
    buffers_.emplace(handle.Slot(), std::move(*buffer));
    return handle;
}

Buffer* ResourceManager::GetBuffer(Handle<Buffer> handle) noexcept
{
    const auto it = buffers_.find(handle.Slot());
    return it != buffers_.end() ? it->second.get() : nullptr;
}

const Buffer* ResourceManager::GetBuffer(Handle<Buffer> handle) const noexcept
{
    const auto it = buffers_.find(handle.Slot());
    return it != buffers_.end() ? it->second.get() : nullptr;
}

bool ResourceManager::DestroyBuffer(Handle<Buffer> handle)
{
    const auto it = buffers_.find(handle.Slot());
    if (it == buffers_.end()) {
        return false;
    }

    retired_buffers_.push_back(std::move(it->second));
    buffers_.erase(it);
    return true;
}

void ResourceManager::CollectGarbage()
{
    retired_buffers_.clear();
}

void ResourceManager::Clear()
{
    buffers_.clear();
    retired_buffers_.clear();
}

}
