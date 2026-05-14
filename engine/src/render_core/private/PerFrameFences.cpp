#include <PerFrameFences.hpp>


namespace tide::render_system::vulkan
{

PerFrameFences::PerFrameFences(const CreateInfo& info)
  : m_device(info.device)
{
  std::uint32_t numFramesInFlight = info.numFramesInFlight;
  m_fences.reserve(numFramesInFlight);
  for (std::uint32_t i = 0; i < numFramesInFlight; i++)
  {
    m_fences.push_back(m_device.createFenceUnique({.flags = vk::FenceCreateFlagBits::eSignaled}));
  }
}

void PerFrameFences::Wait(std::uint32_t frameIndex)
{
  auto res = m_device.waitForFences(m_fences[frameIndex].get(), vk::True, UINT64_MAX);
  assert(res == vk::Result::eSuccess);
}

void PerFrameFences::Reset(std::uint32_t frameIndex)
{
  m_device.resetFences(m_fences[frameIndex].get());
}

} // namespace tide::render_system::vulkan
