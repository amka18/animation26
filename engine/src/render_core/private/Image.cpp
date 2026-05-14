#include <Image.hpp>

namespace tide::render_system::vulkan
{

void Image::Init(const InitInfo& info)
{
  m_type = info.type;
  m_format = info.format;
  m_extent = info.extent;
  m_arrayLayers = info.arrayLayers;
  m_mipLevels = info.mipLevels;
  m_allocator = info.allocator;
  m_device = info.device;

  vk::ImageCreateInfo imageInfo{
    .imageType = m_type,
    .format = m_format,
    .extent = m_extent,
    .mipLevels = m_mipLevels,
    .arrayLayers = m_arrayLayers,
    .samples = info.sampleFlags,
    .tiling = info.tiling,
    .usage = info.imageUsage,
    .sharingMode = info.sharingMode};

  VmaAllocationCreateInfo allocInfo{
    .flags = info.allocationCreate,
    .usage = info.memoryUsage,
    .requiredFlags = 0,
    .preferredFlags = 0,
    .memoryTypeBits = 0,
    .pool = nullptr,
    .pUserData = nullptr,
    .priority = 0.f,
  };

  VkImage image;
  auto result = vmaCreateImage(m_allocator, imageInfo, &allocInfo, &image, &m_allocation, nullptr);
  if (result != VK_SUCCESS)
  {
    spdlog::error("Image creation failed");
  }
  m_image = vk::Image(image);

  assert(m_image && "Image handle must be valid after creation");
}

Image::~Image()
{
  Reset();
}

vk::ImageView Image::GetVkView(vk::ImageAspectFlagBits aspectFlag)
{
  if (!m_view)
  {
    vk::ImageViewCreateInfo viewInfo{
      .image = m_image,
      .viewType = vk::ImageViewType::e2D,
      .format = m_format,
      .subresourceRange = {aspectFlag, 0, 1, 0, 1}};

    m_view = m_device.createImageViewUnique(viewInfo);
  }

  return m_view.get();
}

void Image::Reset()
{
  m_view.reset();

  if (m_image)
  {
    vmaDestroyImage(m_allocator, m_image, m_allocation);
  }

  m_image = vk::Image{};
  m_allocation = {};
  m_allocator = {};
  m_device = vk::Device{};
}

void Image::MoveFrom(Image& image)
{
  m_type = std::exchange(image.m_type, {});
  m_format = std::exchange(image.m_format, {});
  m_extent = std::exchange(image.m_extent, {});
  m_arrayLayers = std::exchange(image.m_arrayLayers, 0);
  m_mipLevels = std::exchange(image.m_mipLevels, 0);
  m_view = std::move(image.m_view);
  m_image = std::exchange(image.m_image, vk::Image{});
  m_allocation = std::exchange(image.m_allocation, {});
  m_allocator = std::exchange(image.m_allocator, {});
  m_device = std::exchange(image.m_device, VK_NULL_HANDLE);
}

Image::Image(Image&& other) noexcept
{
  MoveFrom(other);
}

Image& Image::operator=(Image&& other) noexcept
{
  if (this == &other)
  {
    return *this;
  }
  Reset();
  MoveFrom(other);
  return *this;
}

} // namespace tide::render_system::vulkan
