#pragma once
#include <render_core/export.hpp>

#include <Vulkan.hpp>
#include <Image.hpp>
#include <Buffer.hpp>
#include <CommandBuffer.hpp>
#include <VulkanTools.hpp>

#include <spdlog/spdlog.h>

namespace tide::render_core
{
class VULKAN_CONTEXT_API GpuUploader final
{
public:
  struct CreateInfo
  {
    std::uint32_t stagingBufferSizeBytes;
    vk::Queue transferQueue;
    vk::CommandPool commandPool;
    VmaAllocator allocator;
    vk::Device device;
  };
  GpuUploader(const CreateInfo& info);

  GpuUploader() = delete;

  GpuUploader(const GpuUploader&) = delete;
  GpuUploader& operator=(const GpuUploader&) = delete;

  GpuUploader(GpuUploader&&) = delete;
  GpuUploader& operator=(GpuUploader&&) = delete;

public:
  render_system::vulkan::Image UploadToImage(
    std::uint32_t width, std::uint32_t height, std::span<const std::byte> imageData);
  void UploadToBuffer(
    vk::Buffer targetBuf,
    std::uint32_t targetBufOffset,
    const void* data,
    std::uint32_t size) const;

private:
  std::unique_ptr<Buffer> m_stagingBuffer;
  std::unique_ptr<render_system::vulkan::CommandBuffer> m_uploadCommandBuffer;
  vk::Queue m_transferQueue{};
  VmaAllocator m_allocator{};
  vk::Device m_device{};
};
} // namespace tide::render_core
