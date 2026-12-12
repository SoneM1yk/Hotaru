#pragma once

#include "backend/buffer.h"

#include <hotaru/result.h>

#include <memory>

#include <volk.h>
#include <vk_mem_alloc.h>

namespace hotaru {

class VulkanContext;

class VulkanBuffer final: public Buffer
{
public:
    explicit VulkanBuffer(std::shared_ptr<VulkanContext> context);
    ~VulkanBuffer() override;

    Status Init(const BufferDesc& desc);

    [[nodiscard]] VkBuffer NativeHandle() const noexcept;
    [[nodiscard]] BufferUsage Usage() const noexcept override;
    [[nodiscard]] uint32_t Size() const noexcept override;

private:
    Status Upload(const void* data, VkDeviceSize size);

    std::shared_ptr<VulkanContext> context_;
    VkBuffer buffer_ = VK_NULL_HANDLE;
    VmaAllocation alloc_ = VK_NULL_HANDLE;
    BufferUsage usage_ = BufferUsage::VERTEX;
    VkDeviceSize size_ = 0;
};

}
