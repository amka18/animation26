#include <DescriptorSetLayoutManager.hpp>

namespace tide::render_system::vulkan
{

DescriptorSetLayoutManager::DescriptorSetLayoutManager(const CreateInfo& info)
  : m_device(info.device)
{
  m_layouts.reserve(LAYOUT_RESERVE_COUNT);
}

void DescriptorSetLayoutManager::CreateLayout(
  const std::string& layoutName, std::vector<vk::DescriptorSetLayoutBinding> layoutBindings)
{
  std::uint32_t layoutId = m_layouts.size();

  vk::DescriptorSetLayoutCreateInfo layoutInfo{
    .bindingCount = static_cast<std::uint32_t>(layoutBindings.size()),
    .pBindings = layoutBindings.data()};

  m_layouts.push_back(std::move(m_device.createDescriptorSetLayoutUnique(layoutInfo)));

  m_layoutMap[layoutName] = layoutId;
}

vk::DescriptorSetLayout DescriptorSetLayoutManager::GetVkLayout(std::string layoutName)
{
  std::uint32_t layoutId = GetLayoutId(layoutName);

  return m_layouts[layoutId].get();
}

std::uint32_t DescriptorSetLayoutManager::GetLayoutId(std::string layoutName)
{
  auto it = m_layoutMap.find(layoutName);

  assert(it != m_layoutMap.end());

  return it->second;
}

}; // namespace tide::render_system::vulkan
