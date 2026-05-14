#include <Buffer.hpp>

namespace tide::render_core
{
void Buffer::Init(const InitInfo& info)
{
  m_size = info.size;
  m_allocator = info.allocator;

  vk::BufferCreateInfo bufferInfo{
    .size = m_size, .usage = info.bufferUsage, .sharingMode = info.sharingMode};

  VmaAllocationCreateInfo allocInfo = {};
  allocInfo.usage = info.memoryUsage;
  allocInfo.flags = info.allocationCreate;

  VkBuffer buffer;
  auto result = vmaCreateBuffer(
    m_allocator,
    &static_cast<const VkBufferCreateInfo&>(bufferInfo),
    &allocInfo,
    &buffer,
    &m_allocation,
    nullptr);

  assert(result == VK_SUCCESS);

  m_buffer = vk::Buffer(buffer);
}

void* Buffer::MapMemory()
{
  assert(IsInitialized());

  void* mappedData;
  vmaMapMemory(m_allocator, m_allocation, &mappedData);
  return mappedData;
}

void Buffer::UnmapMemory()
{
  vmaUnmapMemory(m_allocator, m_allocation);
}

void Buffer::CopyToBuffer(std::uint32_t size, std::uint32_t offset, std::span<const std::byte> data)
{
  vmaCopyMemoryToAllocation(m_allocator, data.data(), m_allocation, offset, size);
}

Buffer::~Buffer()
{
  if (!IsInitialized())
  {
    return;
  }
  vmaDestroyBuffer(m_allocator, m_buffer, m_allocation);
}

} // namespace tide::render_core
