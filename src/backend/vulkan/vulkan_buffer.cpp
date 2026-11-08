#include "vulkan_buffer.h"

#include "vulkan_command_list.h"
#include "vulkan_context.h"

#include <cstring>
#include <memory>
#include <utility>

namespace hotaru {

namespace {

VkBufferUsageFlags ToVulkanUsage(BufferUsage usage) noexcept
{
    switch (usage) {
        case BufferUsage::VERTEX:
            return VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;
        case BufferUsage::INDEX:
            return VK_BUFFER_USAGE_INDEX_BUFFER_BIT;
    }
    return 0;
}

} // namespace

VulkanBuffer::VulkanBuffer(std::shared_ptr<VulkanContext> context):
    context_(std::move(context))
{}

VulkanBuffer::~VulkanBuffer()
{
    if (buffer_ != VK_NULL_HANDLE) {
        vmaDestroyBuffer(context_->Allocator(), buffer_, alloc_);
    }
}

Status VulkanBuffer::Init(const BufferDesc& desc)
{
    if (desc.data.empty()) {
        return Failure(ErrorCode::InvalidArgument,
            "Buffer data must not be empty!");
    }

    const VkBufferUsageFlags usage = ToVulkanUsage(desc.usage);
    if (usage == 0) {
        return Failure(ErrorCode::InvalidArgument,
            "Unsupported buffer usage!");
    }

    const VkDeviceSize size = desc.data.size();
    VkBufferCreateInfo create_info {
        .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .size = size,
        .usage = usage | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
        .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
    };

    VmaAllocationCreateInfo alloc_info {
        .usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
    };

    if (vmaCreateBuffer(context_->Allocator(), &create_info, &alloc_info,
            &buffer_, &alloc_, nullptr) != VK_SUCCESS) {
        return Failure(ErrorCode::InitializationFailed,
            "VMA failed to create buffer!");
    }

    if (Status status = Upload(desc.data.data(), size); !status) {
        vmaDestroyBuffer(context_->Allocator(), buffer_, alloc_);
        buffer_ = VK_NULL_HANDLE;
        alloc_ = VK_NULL_HANDLE;
        return status;
    }

    usage_ = desc.usage;
    size_ = size;
    return {};
}

Status VulkanBuffer::Upload(const void* data, VkDeviceSize size)
{
    VkBufferCreateInfo staging_create_info {
        .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .size = size,
        .usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
    };

    VmaAllocationCreateInfo staging_alloc_info {
        .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT |
            VMA_ALLOCATION_CREATE_MAPPED_BIT,
        .usage = VMA_MEMORY_USAGE_AUTO,
    };

    VkBuffer staging_buffer = VK_NULL_HANDLE;
    VmaAllocation staging_alloc = VK_NULL_HANDLE;
    VmaAllocationInfo staging_detail{};
    if (vmaCreateBuffer(context_->Allocator(), &staging_create_info,
            &staging_alloc_info, &staging_buffer, &staging_alloc,
            &staging_detail) != VK_SUCCESS) {
        return Failure(ErrorCode::InitializationFailed,
            "VMA failed to create staging buffer!");
    }
    if (staging_detail.pMappedData == nullptr) {
        vmaDestroyBuffer(
            context_->Allocator(), staging_buffer, staging_alloc);
        return Failure(ErrorCode::RuntimeError,
            "Staging buffer memory is not mapped!");
    }

    std::memcpy(staging_detail.pMappedData, data, size);
    vmaFlushAllocation(context_->Allocator(), staging_alloc, 0, size);

    auto command_list_result = VulkanCommandList::Create(context_);
    if (!command_list_result) {
        vmaDestroyBuffer(
            context_->Allocator(), staging_buffer, staging_alloc);
        return Failure(command_list_result.error());
    }
    std::unique_ptr<CommandList> command_list =
        std::move(command_list_result.value());
    auto* vk_command_list = static_cast<VulkanCommandList*>(command_list.get());

    vk_command_list->Begin();
    vk_command_list->CopyBuffer(staging_buffer, buffer_, size);
    vk_command_list->End();

    Status status;
    if (!vk_command_list->Error()) {
        status = Failure(vk_command_list->Error().error());
    }
    else {
        VkSubmitInfo submit_info {
            .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
            .commandBufferCount = 1,
            .pCommandBuffers = vk_command_list->CommandBuffer(),
        };
        if (vkQueueSubmit(context_->GraphicsQueue(), 1, &submit_info,
                VK_NULL_HANDLE) != VK_SUCCESS) {
            status = Failure(ErrorCode::RuntimeError,
                "Failed to submit buffer upload commands!");
        }
        else if (vkQueueWaitIdle(context_->GraphicsQueue()) != VK_SUCCESS) {
            status = Failure(ErrorCode::RuntimeError,
                "Failed to wait for buffer upload completion!");
        }
    }

    // The staging copy is only needed until the queue has finished.
    vmaDestroyBuffer(context_->Allocator(), staging_buffer, staging_alloc);
    return status;
}

VkBuffer VulkanBuffer::NativeHandle() const noexcept
{
    return buffer_;
}

BufferUsage VulkanBuffer::Usage() const noexcept
{
    return usage_;
}

VkDeviceSize VulkanBuffer::Size() const noexcept
{
    return size_;
}

}
