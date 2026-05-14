#include <GpuBufferManager.hpp>

namespace tide::render_system
{

GpuBufferManager::GpuBufferManager(const CreateInfo& createInfo)
{
  m_bufferAllocator = createInfo.vulkanContext.GetBufferAllocator();
  assert(m_bufferAllocator);

  m_maxVertexBufSize = createInfo.maxVertexBufSize;
  m_maxIndexBufSize = createInfo.maxIndexBufSize;
  assert(m_maxVertexBufSize);
  assert(m_maxIndexBufSize);

  m_vertexBuffer.Init(
    render_core::Buffer::InitInfo{
      .size = m_maxVertexBufSize,
      .bufferUsage = vk::BufferUsageFlagBits::eVertexBuffer | vk::BufferUsageFlagBits::eTransferDst,
      .memoryUsage = VMA_MEMORY_USAGE_AUTO,
      .allocationCreate = VMA_MEMORY_USAGE_GPU_ONLY,
      .allocator = m_bufferAllocator});

  m_indexBuffer.Init(
    render_core::Buffer::InitInfo{
      .size = m_maxIndexBufSize,
      .bufferUsage = vk::BufferUsageFlagBits::eIndexBuffer | vk::BufferUsageFlagBits::eTransferDst,
      .memoryUsage = VMA_MEMORY_USAGE_AUTO,
      .allocationCreate = VMA_MEMORY_USAGE_GPU_ONLY,
      .allocator = m_bufferAllocator});

  assert(m_vertexBuffer.IsInitialized());
  assert(m_indexBuffer.IsInitialized());
}

std::uint32_t GpuBufferManager::LoadVertices(
  const render_core::GpuUploader& gpuLoader, std::span<const std::byte> vertexData)
{
  assert(!vertexData.empty());

  std::uint32_t bufOffset = m_vertexBufSize;
  assert(m_vertexBufSize + vertexData.size_bytes() <= m_maxVertexBufSize);

  gpuLoader.UploadToBuffer(
    m_vertexBuffer.GetVkBuffer(), bufOffset, vertexData.data(), vertexData.size_bytes());

  m_vertexBufSize += vertexData.size_bytes();
  std::uint32_t firstVertex = bufOffset / sizeof(Vertex);

  return firstVertex;
}

std::uint32_t GpuBufferManager::LoadIndices(
  const render_core::GpuUploader& gpuLoader, std::span<const std::byte> indexData)
{
  assert(!indexData.empty());

  std::uint32_t bufOffset = m_indexBufSize;
  assert(m_indexBufSize + indexData.size_bytes() <= m_maxIndexBufSize);

  gpuLoader.UploadToBuffer(
    m_indexBuffer.GetVkBuffer(), bufOffset, indexData.data(), indexData.size_bytes());

  m_indexBufSize += indexData.size_bytes();
  std::uint32_t firstIndex = bufOffset / sizeof(std::uint16_t);

  return firstIndex;
}

} // namespace tide::render_system
