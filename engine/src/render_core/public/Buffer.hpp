#pragma once
#include <render_core/export.hpp>

#include <Vulkan.hpp>
#include <vma/vk_mem_alloc.h>
#include <glm/glm.hpp>

#include <spdlog/spdlog.h>

namespace tide::render_core
{
class VULKAN_CONTEXT_API Buffer final
{
public:
  Buffer() = default;

  Buffer(const Buffer&) = delete;
  Buffer& operator=(const Buffer&) = delete;

  Buffer(Buffer&&) = delete;
  Buffer& operator=(Buffer&&) = delete;

  ~Buffer();

public:
  struct InitInfo
  {
    std::uint32_t size;
    vk::BufferUsageFlags bufferUsage;
    vk::SharingMode sharingMode;
    VmaMemoryUsage memoryUsage;
    VmaAllocationCreateFlags allocationCreate;
    VmaAllocator allocator;
  };
  void Init(const InitInfo& info);

public:
  vk::Buffer GetVkBuffer() const
  {
    assert(IsInitialized());
    return m_buffer;
  }
  std::uint32_t GetSize() const
  {
    assert(IsInitialized());
    return m_size;
  }

public:
  void* MapMemory();
  void UnmapMemory();
  void CopyToBuffer(std::uint32_t size, std::uint32_t offset, std::span<const std::byte> data);
  bool IsInitialized() const { return m_buffer != VK_NULL_HANDLE; }


private:
  std::uint32_t m_size{};
  vk::Buffer m_buffer{};
  VmaAllocator m_allocator{};
  VmaAllocation m_allocation{};
};
} // namespace tide::render_core
