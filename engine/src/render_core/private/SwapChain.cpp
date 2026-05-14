#include <SwapChain.hpp>

namespace tide::render_system::vulkan
{
SwapChain::SwapChain(const CreateInfo& info)
  : m_surface(info.surface)
  , m_device(info.device)
  , m_presentQueue(info.presentQueue)
  , m_extent(info.extent)
  , m_physicalDevice(info.physicalDevice)
  , m_vsync(info.vsync)
{
  m_surface = vk::UniqueSurfaceKHR{
    vk::SurfaceKHR{info.surface},
    vk::detail::ObjectDestroy<vk::Instance, VULKAN_HPP_DEFAULT_DISPATCHER_TYPE>{info.instance}};

  CreateSwapChain();
  CreateImagesViews();
}

void SwapChain::RecreateSwapChain(const RecreateInfo& info)
{
  m_extent = info.extent;

  m_device.waitIdle();

  Cleanup();

  CreateSwapChain();
  CreateImagesViews();
}

void SwapChain::CreateImagesViews()
{
  std::vector<vk::Image> images = m_device.getSwapchainImagesKHR(m_swapChain.get());

  vk::ImageViewCreateInfo imageViewCreateInfo{
    .viewType = vk::ImageViewType::e2D,
    .format = m_surfaceFormat.format,
    .subresourceRange = {vk::ImageAspectFlagBits::eColor, 0, 1, 0, 1}};

  for (vk::Image& image : images)
  {
    imageViewCreateInfo.image = image;
    m_images.emplace_back(
      SwapChainImage{.image = image, .view = m_device.createImageViewUnique(imageViewCreateInfo)});

    m_semaphores.emplace_back(
      SemaphoreImage{
        .presentCompleteSemaphore = m_device.createSemaphore(vk::SemaphoreCreateInfo()),
        .renderFinishedSemaphore = m_device.createSemaphore(vk::SemaphoreCreateInfo())});
  }
}

vk::SurfaceFormatKHR SwapChain::ChooseSwapSurfaceFormat()
{
  return vk::SurfaceFormatKHR{
    .format = vk::Format::eB8G8R8A8Srgb, .colorSpace = vk::ColorSpaceKHR::eSrgbNonlinear};
}

vk::PresentModeKHR SwapChain::ChooseSwapPresentMode()
{
  if (m_vsync)
  {
    return vk::PresentModeKHR::eImmediate;
  }
  return vk::PresentModeKHR::eFifo;
}

std::uint32_t SwapChain::ChooseMinImageCount(vk::SurfaceCapabilitiesKHR surfaceCapabilities)
{
  std::uint32_t minImageCount = std::max(3u, surfaceCapabilities.minImageCount);
  return minImageCount = (surfaceCapabilities.maxImageCount > 0 &&
                          minImageCount > surfaceCapabilities.maxImageCount)
    ? surfaceCapabilities.maxImageCount
    : minImageCount;
}
std::uint32_t SwapChain::ChooseImageCount(vk::SurfaceCapabilitiesKHR surfaceCapabilities)
{
  std::uint32_t imageCount = surfaceCapabilities.minImageCount + 1;
  if (surfaceCapabilities.maxImageCount > 0 && imageCount > surfaceCapabilities.maxImageCount)
  {
    imageCount = surfaceCapabilities.maxImageCount;
  }
  return imageCount;
}

SwapChain::SwapChainData SwapChain::AcquireNextImageKHR()
{
  m_semaphoreIndex = (m_semaphoreIndex + 1) % m_semaphores.size();

  auto [result, index] = m_device.acquireNextImageKHR(
    m_swapChain.get(),
    UINT64_MAX,
    m_semaphores[m_semaphoreIndex].presentCompleteSemaphore,
    nullptr);
  m_imageIndex = index;

  return {
    .result = result,
    .image = m_images[index].image,
    .view = m_images[index].view.get(),
    .extent = m_extent,
    .presentCompleteSemaphore = m_semaphores[m_semaphoreIndex].presentCompleteSemaphore,
    .renderFinishedSemaphore = m_semaphores[m_semaphoreIndex].renderFinishedSemaphore};
}

vk::Result SwapChain::Present()
{
  const vk::PresentInfoKHR presentInfoKHR{
    .waitSemaphoreCount = 1,
    .pWaitSemaphores = &m_semaphores[m_semaphoreIndex].renderFinishedSemaphore,
    .swapchainCount = 1,
    .pSwapchains = &m_swapChain.get(),
    .pImageIndices = &m_imageIndex,
    .pResults = nullptr};

  return m_presentQueue.presentKHR(presentInfoKHR);
}

void SwapChain::CreateSwapChain()
{
  vk::SurfaceCapabilitiesKHR surfaceCapabilities =
    m_physicalDevice.getSurfaceCapabilitiesKHR(m_surface.get());
  std::vector<vk::SurfaceFormatKHR> availableSurfaceFormats =
    m_physicalDevice.getSurfaceFormatsKHR(m_surface.get());

  m_surfaceFormat = ChooseSwapSurfaceFormat();
  m_presentMode = ChooseSwapPresentMode();
  m_minImageCount = ChooseMinImageCount(surfaceCapabilities);
  m_imageCount = ChooseImageCount(surfaceCapabilities);

  vk::SwapchainCreateInfoKHR swapChainCreateInfo{
    .flags = vk::SwapchainCreateFlagsKHR(),
    .surface = m_surface.get(),
    .minImageCount = m_minImageCount,
    .imageFormat = m_surfaceFormat.format,
    .imageColorSpace = m_surfaceFormat.colorSpace,
    .imageExtent = m_extent,
    .imageArrayLayers = 1,
    .imageUsage = vk::ImageUsageFlagBits::eColorAttachment,
    .imageSharingMode = vk::SharingMode::eExclusive,
    .preTransform = surfaceCapabilities.currentTransform,
    .compositeAlpha = vk::CompositeAlphaFlagBitsKHR::eOpaque,
    .presentMode = m_presentMode,
    .clipped = true,
    .oldSwapchain = nullptr};

  swapChainCreateInfo.imageSharingMode = vk::SharingMode::eExclusive;
  swapChainCreateInfo.queueFamilyIndexCount = 0;
  swapChainCreateInfo.pQueueFamilyIndices = nullptr;

  m_swapChain = m_device.createSwapchainKHRUnique(swapChainCreateInfo);
}

void SwapChain::Cleanup()
{
  m_images.clear();
  m_semaphores.clear();
  m_swapChain.reset();
}

} // namespace tide::render_system::vulkan
