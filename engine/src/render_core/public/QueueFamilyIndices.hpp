#pragma once
#include <render_core/export.hpp>
#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#include <vulkan/vulkan.hpp>
#include <spdlog/spdlog.h>

namespace tide::render_system::vulkan
{
class VULKAN_CONTEXT_API QueueFamilyIndices final
{
public:
  QueueFamilyIndices(vk::PhysicalDevice device, vk::SurfaceKHR surface);
  QueueFamilyIndices() = delete;

public:
  const std::vector<std::uint32_t>& GetGraphics() const { return m_graphics; }
  const std::vector<std::uint32_t>& GetPresent() const { return m_present; }
  const std::vector<std::uint32_t>& GetCompute() const { return m_compute; }
  const std::vector<std::uint32_t>& GetTransfer() const { return m_transfer; }
  const std::vector<std::uint32_t>& GetUniversal() const { return m_universal; }

private:
  void FindFamilyIndices(vk::PhysicalDevice device, vk::SurfaceKHR surface);

private:
  std::vector<std::uint32_t> m_graphics;
  std::vector<std::uint32_t> m_present;
  std::vector<std::uint32_t> m_compute;
  std::vector<std::uint32_t> m_transfer;
  std::vector<std::uint32_t> m_universal;
};
} // namespace tide::render_system::vulkan
