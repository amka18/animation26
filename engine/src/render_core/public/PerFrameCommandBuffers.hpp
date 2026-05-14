#pragma once
#include <render_core/export.hpp>
#include <Vulkan.hpp>

namespace tide::render_system::vulkan
{

class VULKAN_CONTEXT_API PerFrameCommandBuffers final
{
public:
  PerFrameCommandBuffers() = default;

  PerFrameCommandBuffers(const PerFrameCommandBuffers&) = delete;
  PerFrameCommandBuffers& operator=(const PerFrameCommandBuffers&) = delete;

  PerFrameCommandBuffers(PerFrameCommandBuffers&&) = delete;
  PerFrameCommandBuffers& operator=(PerFrameCommandBuffers&&) = delete;

public:
  struct InitInfo
  {
    std::uint32_t numFramesInFlight;
    vk::CommandPool commandPool;
    vk::Device device;
  };
  void Init(const InitInfo& info);

  vk::CommandBuffer GetVkCommandBuffer(std::uint32_t frameIndex)
  {
    return m_commandBuffers[frameIndex].get();
  }

private:
  std::vector<vk::UniqueCommandBuffer> m_commandBuffers;
};
} // namespace tide::render_system::vulkan
