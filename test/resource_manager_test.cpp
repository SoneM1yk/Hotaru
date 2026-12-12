#include "backend/buffer.h"
#include "backend/driver.h"
#include "backend/vulkan/vulkan_context.h"
#include "backend/vulkan/vulkan_driver.h"
#include "resource/resource_manager.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>
#include <span>

namespace hotaru {
namespace {

std::span<const std::byte> AsBytes(const std::array<float, 9>& vertices)
{
    return std::as_bytes(std::span(vertices));
}

TEST(ResourceManagerTest, CreatesAndDestroysBuffers)
{
    auto context = VulkanContext::Create(SurfaceType::NONE);
    ASSERT_TRUE(context.has_value()) << context.error().message;

    VulkanDriver driver(*context);
    ResourceManager resources(&driver);
    std::array<float, 9> vertices {
        -0.5f, -0.5f, 0.0f,
         0.5f, -0.5f, 0.0f,
         0.0f,  0.5f, 0.0f,
    };
    BufferDesc desc {
        .usage = BufferUsage::VERTEX,
        .data = AsBytes(vertices),
    };

    const auto handle = resources.CreateBuffer(desc);

    ASSERT_TRUE(handle.has_value()) << handle.error().message;
    ASSERT_TRUE(handle->IsValid());
    Buffer* buffer = resources.GetBuffer(*handle);
    ASSERT_NE(buffer, nullptr);
    EXPECT_EQ(buffer->Usage(), BufferUsage::VERTEX);

    EXPECT_TRUE(resources.DestroyBuffer(*handle));
    EXPECT_EQ(resources.GetBuffer(*handle), nullptr);
    EXPECT_FALSE(resources.DestroyBuffer(*handle));
    resources.CollectGarbage();
}

TEST(ResourceManagerTest, PropagatesCreationFailures)
{
    auto context = VulkanContext::Create(SurfaceType::NONE);
    ASSERT_TRUE(context.has_value()) << context.error().message;

    VulkanDriver driver(*context);
    ResourceManager resources(&driver);
    BufferDesc desc {
        .usage = BufferUsage::VERTEX,
        .data = {},
    };

    const auto handle = resources.CreateBuffer(desc);

    ASSERT_FALSE(handle.has_value());
    EXPECT_EQ(handle.error().code, ErrorCode::InvalidArgument);
}

TEST(ResourceManagerTest, CreatesIndexBuffers)
{
    auto context = VulkanContext::Create(SurfaceType::NONE);
    ASSERT_TRUE(context.has_value()) << context.error().message;

    VulkanDriver driver(*context);
    ResourceManager resources(&driver);
    std::array<uint32_t, 3> indices {0, 1, 2};
    BufferDesc desc {
        .usage = BufferUsage::INDEX,
        .data = std::span<const std::byte>(
            reinterpret_cast<const std::byte*>(indices.data()),
            indices.size() * sizeof(uint32_t)),
    };

    const auto handle = resources.CreateBuffer(desc);

    ASSERT_TRUE(handle.has_value()) << handle.error().message;
    const Buffer* buffer = resources.GetBuffer(*handle);
    ASSERT_NE(buffer, nullptr);
    EXPECT_EQ(buffer->Usage(), BufferUsage::INDEX);
}

} // namespace
} // namespace hotaru
