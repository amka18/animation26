#pragma once
#include <render_core/export.hpp>
#include <Vulkan.hpp>

#include <spdlog/spdlog.h>

namespace tide::render_system::vulkan
{
class VULKAN_CONTEXT_API PerFrameFences final
{
public:
  struct CreateInfo
  {
    std::uint32_t numFramesInFlight;
    vk::Device device;
  };
  PerFrameFences(const CreateInfo& info);

  PerFrameFences() = delete;

  PerFrameFences(const PerFrameFences&) = delete;
  PerFrameFences& operator=(const PerFrameFences&) = delete;

  PerFrameFences(PerFrameFences&&) = delete;
  PerFrameFences& operator=(PerFrameFences&&) = delete;

public:
  vk::Fence GetVkFence(std::uint32_t frameIndex) const { return m_fences[frameIndex].get(); }
  void Wait(std::uint32_t frameIndex);
  void Reset(std::uint32_t frameIndex);

private:
  vk::Device m_device;
  std::vector<vk::UniqueFence> m_fences;
};
} // namespace tide::render_system::vulkan
