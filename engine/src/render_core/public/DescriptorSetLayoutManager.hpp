#pragma once
#include <render_core/export.hpp>
#include <Vulkan.hpp>

#include <spdlog/spdlog.h>

namespace tide::render_system::vulkan
{
constexpr std::size_t LAYOUT_RESERVE_COUNT = 10;

class VULKAN_CONTEXT_API DescriptorSetLayoutManager final
{
public:
  struct CreateInfo
  {
    vk::Device device;
  };
  DescriptorSetLayoutManager(const CreateInfo& info);

  DescriptorSetLayoutManager() = delete;

  DescriptorSetLayoutManager(const DescriptorSetLayoutManager&) = delete;
  DescriptorSetLayoutManager& operator=(const DescriptorSetLayoutManager&) = delete;

  DescriptorSetLayoutManager(DescriptorSetLayoutManager&&) = delete;
  DescriptorSetLayoutManager& operator=(DescriptorSetLayoutManager&&) = delete;

public:
  void CreateLayout(
    const std::string& layoutName, std::vector<vk::DescriptorSetLayoutBinding> layoutBindings);
  vk::DescriptorSetLayout GetVkLayout(std::string layoutName);

private:
  std::uint32_t GetLayoutId(std::string layoutName);


private:
  std::vector<vk::UniqueDescriptorSetLayout> m_layouts;
  std::unordered_map<std::string, std::uint32_t> m_layoutMap;
  vk::Device m_device;
};
} // namespace tide::render_system::vulkan
