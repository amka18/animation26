#pragma once
#include <render_system/export.hpp>

#include <VulkanContext.hpp>
#include <GpuUploader.hpp>
#include <Buffer.hpp>
#include <Vertex.hpp>

#include <glm/glm.hpp>

namespace tide::render_system
{

class RENDER_SYSTEM_API GpuBufferManager final
{
public:
  struct CreateInfo
  {
    std::uint32_t maxVertexBufSize = 4096 * 4096;
    std::uint32_t maxIndexBufSize = 4096 * 4096;
    const vulkan::VulkanContext& vulkanContext;
  };
  GpuBufferManager(const CreateInfo& createInfo);

  GpuBufferManager() = delete;

  GpuBufferManager(const GpuBufferManager&) = delete;
  GpuBufferManager(GpuBufferManager&&) = delete;

  GpuBufferManager& operator=(const GpuBufferManager&) = delete;
  GpuBufferManager& operator=(GpuBufferManager&&) = delete;

public:
  std::uint32_t LoadVertices(
    const render_core::GpuUploader& gpuLoader, std::span<const std::byte> vertexData);
  std::uint32_t LoadIndices(
    const render_core::GpuUploader& gpuLoader, std::span<const std::byte> indexData);

  vk::Buffer GetVkVertexBuffer() const { return m_vertexBuffer.GetVkBuffer(); }
  vk::Buffer GetVkIndexBuffer() const { return m_indexBuffer.GetVkBuffer(); }

private:
  std::uint32_t m_maxVertexBufSize{};
  std::uint32_t m_maxIndexBufSize{};

  std::uint32_t m_vertexBufSize{};
  render_core::Buffer m_vertexBuffer{};

  std::uint32_t m_indexBufSize{};
  render_core::Buffer m_indexBuffer{};

  VmaAllocator m_bufferAllocator{};
};

} // namespace tide::render_system
