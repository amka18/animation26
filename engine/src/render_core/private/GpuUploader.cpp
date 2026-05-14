#include <GpuUploader.hpp>


namespace tide::render_core
{

GpuUploader::GpuUploader(const CreateInfo& info)
  : m_transferQueue(info.transferQueue)
  , m_allocator(info.allocator)
  , m_device(info.device)
  , m_stagingBuffer(std::make_unique<render_core::Buffer>())
  , m_uploadCommandBuffer(std::make_unique<render_system::vulkan::CommandBuffer>())
{
  m_stagingBuffer->Init(
    render_core::Buffer::InitInfo{
      .size = info.stagingBufferSizeBytes,
      .bufferUsage = vk::BufferUsageFlagBits::eTransferDst | vk::BufferUsageFlagBits::eTransferSrc,
      .memoryUsage = VMA_MEMORY_USAGE_AUTO,
      .allocationCreate =
        VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT,
      .allocator = info.allocator});

  m_uploadCommandBuffer->Init(
    render_system::vulkan::CommandBuffer::InitInfo{
      .submitQueue = info.transferQueue, .commandPool = info.commandPool, .device = m_device});
}

render_system::vulkan::Image GpuUploader::UploadToImage(
  std::uint32_t width, std::uint32_t height, std::span<const std::byte> imageData)
{
  render_system::vulkan::Image image;

  assert(imageData.size_bytes() < m_stagingBuffer->GetSize());

  image.Init(
    render_system::vulkan::Image::InitInfo{
      .type = vk::ImageType::e2D,
      .format = vk::Format::eR8G8B8A8Unorm,
      .extent = {width, height, 1},
      .arrayLayers = 1,
      .mipLevels = 1,
      .tiling = vk::ImageTiling::eOptimal,
      .sampleFlags = vk::SampleCountFlagBits::e1,
      .imageUsage = vk::ImageUsageFlagBits::eSampled | vk::ImageUsageFlagBits::eTransferDst,
      .sharingMode = vk::SharingMode::eExclusive,
      .memoryUsage = VMA_MEMORY_USAGE_AUTO,
      .allocationCreate = VMA_MEMORY_USAGE_GPU_ONLY,
      .allocator = m_allocator,
      .device = m_device});

  memcpy(m_stagingBuffer->MapMemory(), imageData.data(), imageData.size_bytes());
  m_stagingBuffer->UnmapMemory();

  vk::Image vkImage = image.GetVkImage();

  vk::CommandBuffer commandBuffer = m_uploadCommandBuffer->GetVkCommandBuffer();
  commandBuffer.begin(
    vk::CommandBufferBeginInfo{.flags = vk::CommandBufferUsageFlagBits::eOneTimeSubmit});

  render_system::vulkan::VulkanTools::SetImageBarrier(
    vkImage,
    commandBuffer,
    vk::ImageLayout::eUndefined,
    vk::ImageLayout::eTransferDstOptimal,
    vk::AccessFlags2{},
    vk::AccessFlagBits2::eTransferWrite,
    vk::PipelineStageFlagBits2::eTopOfPipe,
    vk::PipelineStageFlagBits2::eTransfer,
    vk::ImageAspectFlagBits::eColor);

  vk::BufferImageCopy region{
    .bufferOffset = 0,
    .bufferRowLength = 0,
    .bufferImageHeight = 0,
    .imageSubresource = {vk::ImageAspectFlagBits::eColor, 0, 0, 1},
    .imageOffset = {0, 0, 0},
    .imageExtent = image.GetVkExtent()};


  commandBuffer.copyBufferToImage(
    m_stagingBuffer->GetVkBuffer(), vkImage, vk::ImageLayout::eTransferDstOptimal, {region});

  render_system::vulkan::VulkanTools::SetImageBarrier(
    vkImage,
    commandBuffer,
    vk::ImageLayout::eTransferDstOptimal,
    vk::ImageLayout::eShaderReadOnlyOptimal,
    vk::AccessFlagBits2::eTransferWrite,
    vk::AccessFlagBits2::eColorAttachmentRead,
    vk::PipelineStageFlagBits2::eTransfer,
    vk::PipelineStageFlagBits2::eFragmentShader,
    vk::ImageAspectFlagBits::eColor);
  commandBuffer.end();

  m_transferQueue.submit(
    vk::SubmitInfo{.commandBufferCount = 1, .pCommandBuffers = &commandBuffer}, nullptr);
  m_transferQueue.waitIdle();

  return image;
}

void GpuUploader::UploadToBuffer(
  vk::Buffer targetBuffer,
  std::uint32_t targetBufOffset,
  const void* data,
  std::uint32_t dataSize) const
{
  assert(dataSize < m_stagingBuffer->GetSize());

  memcpy(m_stagingBuffer->MapMemory(), data, dataSize);
  m_stagingBuffer->UnmapMemory();

  vk::CommandBuffer commandBuffer = m_uploadCommandBuffer->GetVkCommandBuffer();

  commandBuffer.begin(
    vk::CommandBufferBeginInfo{.flags = vk::CommandBufferUsageFlagBits::eOneTimeSubmit});
  commandBuffer.copyBuffer(
    m_stagingBuffer->GetVkBuffer(), targetBuffer, vk::BufferCopy(0, targetBufOffset, dataSize));
  commandBuffer.end();

  m_transferQueue.submit(
    vk::SubmitInfo{.commandBufferCount = 1, .pCommandBuffers = &commandBuffer}, nullptr);
  m_transferQueue.waitIdle();
}

} // namespace tide::render_core
