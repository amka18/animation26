#pragma once
#include <render_core/export.hpp>
#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#include <vulkan/vulkan.hpp>

namespace tide::render_system::vulkan
{
class VULKAN_CONTEXT_API VulkanTools final
{
public:
  VulkanTools() = default;

public:
  static void SetImageBarrier(
    vk::Image image,
    vk::CommandBuffer commandBuffer,
    vk::ImageLayout oldLayout,
    vk::ImageLayout newLayout,
    vk::AccessFlags2 srcAccessMask,
    vk::AccessFlags2 dstAccessMask,
    vk::PipelineStageFlags2 srcStageMask,
    vk::PipelineStageFlags2 dstStageMask,
    vk::ImageAspectFlagBits aspectFlag);
};
} // namespace tide::render_system::vulkan
