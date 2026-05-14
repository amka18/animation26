#pragma once
#include <render_core/export.hpp>
#include <Vulkan.hpp>

#include <Image.hpp>
#include <Sampler.hpp>

namespace tide::render_system::vulkan
{

constexpr std::uint32_t MAX_DESCRIPTOR_SET = 10;
constexpr std::uint32_t MAX_UNIFORM_BUFFER = 10000;
constexpr std::uint32_t MAX_STORAGE_BUFFER = 10000;
constexpr std::uint32_t MAX_COMBINE_IMAGE_SAMPLER = 2000;


class VULKAN_CONTEXT_API DescriptorSets final
{
public:
  DescriptorSets() = default;

  DescriptorSets(const DescriptorSets&) = delete;
  DescriptorSets& operator=(const DescriptorSets&) = delete;

  DescriptorSets(DescriptorSets&&) = delete;
  DescriptorSets& operator=(DescriptorSets&&) = delete;

public:
  vk::DescriptorSet GetVkDescriptorSet(std::uint32_t set) { return m_sets[set].get(); }

public:
  struct InitInfo
  {
    vk::Device device;
  };
  void Init(const InitInfo& info);

public:
  void CreateDescriptorSet(std::uint32_t set, vk::DescriptorSetLayout layout);

  struct TextureBinding
  {
    vk::ImageView view;
    vk::Sampler sampler;
  };
  void WriteDescriptorSet(
    std::uint32_t set, std::uint32_t firstElementInd, std::vector<TextureBinding> textureBindings);

  struct BufferBinding
  {
    std::uint32_t size{};
    vk::DescriptorType bufferType = vk::DescriptorType::eStorageBuffer;
    vk::Buffer vkBuffer;
  };
  void WriteDescriptorSet(
    std::uint32_t set, std::uint32_t offsetBuffer, BufferBinding bufferBinding);

private:
  std::vector<vk::UniqueDescriptorSet> m_sets;
  vk::UniqueDescriptorPool m_pool;
  vk::Device m_device;
};
} // namespace tide::render_system::vulkan
