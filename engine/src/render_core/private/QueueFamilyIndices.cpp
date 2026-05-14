#include <QueueFamilyIndices.hpp>

namespace tide::render_system::vulkan
{

QueueFamilyIndices::QueueFamilyIndices(vk::PhysicalDevice device, vk::SurfaceKHR surface)
{
  FindFamilyIndices(device, surface);
}

void QueueFamilyIndices::FindFamilyIndices(vk::PhysicalDevice device, vk::SurfaceKHR surface)
{
  std::vector<vk::QueueFamilyProperties> queueFamilyProps = device.getQueueFamilyProperties();

  for (std::uint32_t index = 0; index < queueFamilyProps.size(); index++)
  {
    const vk::QueueFamilyProperties& family = queueFamilyProps[index];

    bool universalFlag = true;

    if (family.queueFlags & vk::QueueFlagBits::eGraphics)
    {
      m_graphics.push_back(index);
    }
    else
    {
      universalFlag = false;
    }

    if (device.getSurfaceSupportKHR(index, surface))
    {
      m_present.push_back(index);
    }
    else
    {
      universalFlag = false;
    }

    if (family.queueFlags & vk::QueueFlagBits::eCompute)
    {
      m_compute.push_back(index);
    }
    else
    {
      universalFlag = false;
    }

    if (family.queueFlags & vk::QueueFlagBits::eTransfer)
    {
      m_transfer.push_back(index);
    }
    else
    {
      universalFlag = false;
    }

    if (universalFlag)
    {
      m_universal.push_back(index);
    }
  }
}
} // namespace tide::render_system::vulkan
