#pragma once
#include <render_core/export.hpp>

#include <Vulkan.hpp>

#include <spdlog/spdlog.h>

namespace tide::render_system::vulkan
{
class VULKAN_CONTEXT_API SwapChain final
{
public:
  struct CreateInfo
  {
    vk::Extent2D extent;
    vk::PresentModeKHR presentMode;
    vk::Instance instance;
    vk::SurfaceKHR surface;
    vk::PhysicalDevice physicalDevice;
    vk::Device device;
    vk::Queue presentQueue;
    bool vsync = false;
  };
  SwapChain(const CreateInfo& info);

  SwapChain(const SwapChain&) = delete;
  SwapChain& operator=(const SwapChain&) = delete;

  SwapChain(SwapChain&&) = delete;
  SwapChain& operator=(SwapChain&&) = delete;

public:
  vk::SwapchainKHR GetVkSwapChain() { return m_swapChain.get(); }
  vk::Format GetVkFormat() const { return m_surfaceFormat.format; }
  vk::Extent2D GetVkExtent() const { return m_extent; }
  vk::Image GetVkImage(std::uint32_t index) { return m_images[index].image; }
  vk::ImageView GetVkImageView(std::uint32_t index) { return m_images[index].view.get(); }

public:
  struct RecreateInfo
  {
    vk::Extent2D extent;
  };
  void RecreateSwapChain(const RecreateInfo& info);

  struct SwapChainData
  {
    vk::Result result;
    vk::Image image;
    vk::ImageView view;
    vk::Extent2D extent;
    vk::Semaphore presentCompleteSemaphore;
    vk::Semaphore renderFinishedSemaphore;
  };
  SwapChainData AcquireNextImageKHR();

  vk::Result Present();

private:
  std::uint32_t ChooseMinImageCount(vk::SurfaceCapabilitiesKHR surfaceCapabilities);
  std::uint32_t ChooseImageCount(vk::SurfaceCapabilitiesKHR surfaceCapabilities);
  vk::SurfaceFormatKHR ChooseSwapSurfaceFormat();
  vk::PresentModeKHR ChooseSwapPresentMode();
  void CreateSwapChain();
  void CreateImagesViews();
  void Cleanup();

private:
  struct SwapChainImage
  {
    vk::Image image;
    vk::UniqueImageView view;
  };
  std::vector<SwapChainImage> m_images;

  struct SemaphoreImage
  {
    vk::Semaphore presentCompleteSemaphore;
    vk::Semaphore renderFinishedSemaphore;
  };
  std::vector<SemaphoreImage> m_semaphores;

  std::uint32_t m_imageCount{};
  std::uint32_t m_minImageCount{};

  std::uint32_t m_semaphoreIndex = 0;
  std::uint32_t m_imageIndex = 0;

  vk::SurfaceFormatKHR m_surfaceFormat{};
  vk::PresentModeKHR m_presentMode{};
  vk::Extent2D m_extent{};


  vk::PhysicalDevice m_physicalDevice{};
  vk::UniqueSurfaceKHR m_surface;
  vk::UniqueSwapchainKHR m_swapChain;
  vk::Device m_device;
  vk::Queue m_presentQueue{};
  bool m_vsync{};
};
} // namespace tide::render_system::vulkan
