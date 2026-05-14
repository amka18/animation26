#pragma once
#include <render_core/export.hpp>
#include <Vulkan.hpp>

namespace tide::render_system::vulkan
{
class VULKAN_CONTEXT_API Sampler final
{
public:
  Sampler() = default;

  Sampler(const Sampler&) = delete;
  Sampler& operator=(const Sampler&) = delete;

  Sampler(Sampler&&) noexcept;
  Sampler& operator=(Sampler&&) noexcept;

public:
  struct InitInfo
  {
    vk::Device device;
  };
  void Init(const InitInfo& info);

public:
  vk::Sampler GetVkSampler() const { return m_sampler.get(); }

private:
  void Reset();
  void MoveFrom(Sampler& sampler);

private:
  vk::UniqueSampler m_sampler;
};
} // namespace tide::render_system::vulkan
