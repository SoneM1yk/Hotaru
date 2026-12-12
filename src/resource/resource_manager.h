#pragma once

#include "backend/buffer.h"
#include "resource/handle.h"

#include <hotaru/result.h>

#include <cstdint>
#include <memory>
#include <unordered_map>
#include <vector>

namespace hotaru {

class Driver;

// Backend-agnostic bookkeeping for engine resources. Backends stay responsible
// for creating the underlying objects through Driver; this class only maps
// handles to them and defers destruction.
class ResourceManager
{
public:
    ResourceManager(Driver* driver);

    [[nodiscard]] Result<Handle<Buffer>>
    CreateBuffer(const BufferDesc& desc);

    [[nodiscard]] Buffer* GetBuffer(Handle<Buffer> handle) noexcept;
    [[nodiscard]] const Buffer* GetBuffer(Handle<Buffer> handle) const noexcept;

    // Invalidates the handle immediately and defers the GPU resource's
    // destruction until CollectGarbage() is called at a safe point.
    [[nodiscard]] bool DestroyBuffer(Handle<Buffer> handle);

    // Releases all retired resources. Only call when no submitted work can
    // still reference them (for example after Driver::WaitIdle()).
    void CollectGarbage();

    // Releases everything owned by the manager. Use during teardown only.
    void Clear();

private:
    // Slots are allocated monotonically and not reused, so the slot alone
    // identifies a live buffer in this placeholder implementation.
    std::unordered_map<uint32_t, std::unique_ptr<Buffer>> buffers_;
    std::vector<std::unique_ptr<Buffer>> retired_buffers_;
    uint32_t next_slot_ = 0;

    Driver* driver_;
};

}
