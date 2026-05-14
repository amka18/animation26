#include <DescriptorSets.hpp>

namespace tide::render_system::vulkan
{

void DescriptorSets::Init(const InitInfo& info)
{
  m_device = info.device;

  m_sets.reserve(MAX_DESCRIPTOR_SET);

  std::array<vk::DescriptorPoolSize, 3> poolSize = {
    vk::DescriptorPoolSize(vk::DescriptorType::eUniformBuffer, MAX_UNIFORM_BUFFER),
    vk::DescriptorPoolSize(vk::DescriptorType::eStorageBuffer, MAX_STORAGE_BUFFER),
    vk::DescriptorPoolSize(vk::DescriptorType::eCombinedImageSampler, MAX_COMBINE_IMAGE_SAMPLER)};

  vk::DescriptorPoolCreateInfo poolInfo{
    .flags = vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet,
    .maxSets = MAX_DESCRIPTOR_SET,
    .poolSizeCount = poolSize.size(),
    .pPoolSizes = poolSize.data()};

  m_pool = m_device.createDescriptorPoolUnique(poolInfo);
}


void DescriptorSets::WriteDescriptorSet(
  std::uint32_t set, std::uint32_t firstElementInd, std::vector<TextureBinding> textureBindings)
{
  std::uint32_t textureCount = static_cast<std::uint32_t>(textureBindings.size());

  std::vector<vk::DescriptorImageInfo> textureInfos;
  textureInfos.reserve(textureCount);

  for (auto& texture : textureBindings)
  {
    textureInfos.push_back(
      vk::DescriptorImageInfo{
        .sampler = texture.sampler,
        .imageView = texture.view,
        .imageLayout = vk::ImageLayout::eShaderReadOnlyOptimal});
  }

  vk::WriteDescriptorSet write{
    .dstSet = m_sets[set].get(),
    .dstBinding = 0,
    .dstArrayElement = firstElementInd,
    .descriptorCount = static_cast<std::uint32_t>(textureCount),
    .descriptorType = vk::DescriptorType::eCombinedImageSampler,
    .pImageInfo = textureInfos.data()};

  m_device.updateDescriptorSets(1, &write, 0, nullptr);
}

void DescriptorSets::WriteDescriptorSet(
  std::uint32_t set, std::uint32_t offsetBuffer, BufferBinding bufferBinding)
{
  vk::DescriptorBufferInfo bufferInfo{
    .buffer = bufferBinding.vkBuffer, .offset = offsetBuffer, .range = bufferBinding.size};


  vk::WriteDescriptorSet write{
    .dstSet = m_sets[set].get(),
    .dstBinding = 0,
    .dstArrayElement = 0,
    .descriptorCount = 1,
    .descriptorType = bufferBinding.bufferType,
    .pBufferInfo = &bufferInfo};

  m_device.updateDescriptorSets(1, &write, 0, nullptr);
}

void DescriptorSets::CreateDescriptorSet(std::uint32_t set, vk::DescriptorSetLayout layout)
{
  std::uint32_t setsSize = m_sets.size();

  vk::DescriptorSetAllocateInfo allocInfo{
    .descriptorPool = m_pool.get(), .descriptorSetCount = 1, .pSetLayouts = &layout};

  m_sets.push_back(std::move(m_device.allocateDescriptorSetsUnique(allocInfo).front()));
}

} // namespace tide::render_system::vulkan
