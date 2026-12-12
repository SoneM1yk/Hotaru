#include "backend/driver.h"
#include "backend/buffer.h"
#include "backend/vulkan/vulkan_context.h"
#include "backend/vulkan/vulkan_driver.h"

#include <gtest/gtest.h>

#include <array>
#include <span>

namespace hotaru {
namespace {

std::span<const std::byte> AsBytes(const std::array<float, 9>& vertices)
{
    return std::as_bytes(std::span(vertices));
}

TEST(VulkanBufferTest, CreatesVertexBuffer)
{
    auto context = VulkanContext::Create(SurfaceType::NONE);
    ASSERT_TRUE(context.has_value()) << context.error().message;

    VulkanDriver driver(*context);
    std::array<float, 9> vertices {
        -0.5f, -0.5f, 0.0f,
         0.5f, -0.5f, 0.0f,
         0.0f,  0.5f, 0.0f,
    };

    BufferDesc desc {
        .usage = BufferUsage::VERTEX,
        .data = AsBytes(vertices),
    };

    const auto buffer = driver.CreateBuffer(desc);

    ASSERT_TRUE(buffer.has_value()) << buffer.error().message;
    ASSERT_NE(buffer->get(), nullptr);
    EXPECT_EQ((*buffer)->Usage(), BufferUsage::VERTEX);
}

TEST(VulkanBufferTest, RejectsEmptyBuffer)
{
    auto context = VulkanContext::Create(SurfaceType::NONE);
    ASSERT_TRUE(context.has_value()) << context.error().message;

    VulkanDriver driver(*context);
    BufferDesc desc {
        .usage = BufferUsage::VERTEX,
        .data = {},
    };

    const auto buffer = driver.CreateBuffer(desc);

    ASSERT_FALSE(buffer.has_value());
    EXPECT_EQ(buffer.error().code, ErrorCode::InvalidArgument);
}

} // namespace
} // namespace hotaru
