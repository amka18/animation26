#include <PerFrameCommandBuffers.hpp>

namespace tide::render_system::vulkan
{

void PerFrameCommandBuffers::Init(const InitInfo& info)
{
  auto numFrameInFlight = info.numFramesInFlight;

  vk::CommandBufferAllocateInfo allocInfo{
    .commandPool = info.commandPool,
    .level = vk::CommandBufferLevel::ePrimary,
    .commandBufferCount = numFrameInFlight};

  auto commandBuffers = info.device.allocateCommandBuffersUnique(allocInfo);
  m_commandBuffers.reserve(numFrameInFlight);
  for (std::uint32_t index = 0; index < numFrameInFlight; index++)
  {
    m_commandBuffers.push_back(std::move(commandBuffers[index]));
  }
}

} // namespace tide::render_system::vulkan
