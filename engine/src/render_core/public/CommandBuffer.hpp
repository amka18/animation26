#pragma once
#include <render_core/export.hpp>
#include <Vulkan.hpp>

namespace tide::render_system::vulkan
{
class VULKAN_CONTEXT_API CommandBuffer final
{
public:
  CommandBuffer() = default;

  CommandBuffer(const CommandBuffer&) = delete;
  CommandBuffer& operator=(const CommandBuffer&) = delete;

  CommandBuffer(CommandBuffer&&) = delete;
  CommandBuffer& operator=(CommandBuffer&&) = delete;

public:
  struct InitInfo
  {
    vk::Queue submitQueue;
    vk::CommandPool commandPool;
    vk::Device device;
  };
  void Init(const InitInfo& info);

public:
  vk::CommandBuffer GetVkCommandBuffer() const { return m_commandBuffer.get(); }
  void Submit();

private:
  vk::Queue m_submitQueue;
  vk::UniqueCommandBuffer m_commandBuffer;
};
} // namespace tide::render_system::vulkan
