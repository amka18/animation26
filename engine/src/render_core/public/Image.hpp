#pragma once
#include <render_core/export.hpp>
#include <Vulkan.hpp>
#include <vma/vk_mem_alloc.h>
#include <spdlog/spdlog.h>


namespace tide::render_system::vulkan
{
class VULKAN_CONTEXT_API Image final
{
public:
  Image() = default;

  Image(const Image&) = delete;
  Image& operator=(const Image&) = delete;

  Image(Image&& other) noexcept;
  Image& operator=(Image&& other) noexcept;

  ~Image();

public:
  struct InitInfo
  {
    vk::ImageType type;
    vk::Format format;
    vk::Extent3D extent;
    std::uint32_t arrayLayers;
    std::uint32_t mipLevels;
    vk::ImageTiling tiling;
    vk::SampleCountFlagBits sampleFlags;
    vk::ImageUsageFlags imageUsage;
    vk::SharingMode sharingMode;
    VmaMemoryUsage memoryUsage;
    VmaAllocationCreateFlags allocationCreate;
    VmaAllocator allocator;
    vk::Device device;
  };
  void Init(const InitInfo& info);

public:
  vk::Image GetVkImage() const { return m_image; }
  vk::Extent3D GetVkExtent() const { return m_extent; }
  vk::ImageView GetVkView(vk::ImageAspectFlagBits aspectFlag = vk::ImageAspectFlagBits::eColor);

private:
  void Reset();
  void MoveFrom(Image& image);

private:
  vk::ImageType m_type;
  vk::Format m_format;
  vk::Extent3D m_extent;
  std::uint32_t m_arrayLayers;
  std::uint32_t m_mipLevels;

  vk::UniqueImageView m_view;

  vk::Image m_image;

  VmaAllocation m_allocation;
  VmaAllocator m_allocator;
  vk::Device m_device;
};
} // namespace tide::render_system::vulkan
