#include <CommandBuffer.hpp>

namespace tide::render_system::vulkan
{

void CommandBuffer::Init(const InitInfo& info)
{
  m_submitQueue = info.submitQueue;

  vk::CommandBufferAllocateInfo allocInfo{
    .commandPool = info.commandPool,
    .level = vk::CommandBufferLevel::ePrimary,
    .commandBufferCount = 1};
  m_commandBuffer = std::move(info.device.allocateCommandBuffersUnique(allocInfo).front());
}

void CommandBuffer::Submit()
{
  m_submitQueue.submit(
    vk::SubmitInfo{.commandBufferCount = 1, .pCommandBuffers = &m_commandBuffer.get()}, nullptr);
}

} // namespace tide::render_system::vulkan
