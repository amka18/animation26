#pragma once
#include <functional>
#include <memory>
#include <render_core/export.hpp>

#include <Vulkan.hpp>

#include <spdlog/spdlog.h>

// #include <GLFW/glfw3.h>
#include <SwapChain.hpp>
#include <ShaderProgramManager.hpp>
#include <GraphicPipeline.hpp>
#include <QueueFamilyIndices.hpp>
#include <vma/vk_mem_alloc.h>
#include <DescriptorSetLayoutManager.hpp>

namespace tide::render_system::vulkan
{
class VULKAN_CONTEXT_API VulkanContext final
{
public:
  struct CreateInfo
  {
    std::string appName;
    std::uint32_t appVersion;
    std::span<const char*> instanceExtensions;
  };

  VulkanContext(const CreateInfo& info);
  VulkanContext() = delete;

  VulkanContext(const VulkanContext&) = delete;
  VulkanContext& operator=(const VulkanContext&) = delete;

  VulkanContext(VulkanContext&&) = delete;
  VulkanContext& operator=(VulkanContext&&) = delete;

public:
  struct SetupRenderingDeviceInfo
  {
    vk::SurfaceKHR surface;
    std::uint32_t maxFramesInFlight;
    std::span<const char*> deviceExtensions;
  };
  void SetupRenderingDevice(const SetupRenderingDeviceInfo& info);


public:
  vk::Instance GetVkInstance() const { return m_instance.get(); }
  vk::PhysicalDevice GetVkPhysicalDevice() const { return m_physicalDevice; }
  vk::Device GetVkDevice() const { return m_device.get(); }
  ShaderProgramManager& GetShaderProgramManager() const { return *m_shaderProgramManager; }
  VmaAllocator GetBufferAllocator() const { return m_allocator.get(); }
  vk::Queue GetVkUniversalQueue() const { return m_universalQueue; }
  std::uint32_t GetUniversalFamilyIndex() const { return m_universalFamilyIndex; }
  DescriptorSetLayoutManager& GetDescriptorSetLayoutManager() const
  {
    return *m_descriptorSetLayoutManager;
  }
  vk::CommandPool GetVkCommandPool() const { return m_commandPool.get(); }

private:
  vk::UniqueInstance CreateInstance(const CreateInfo& info);
  vk::PhysicalDevice SelectPhysicalDevice();
  vk::UniqueDevice CreateLogicalDevice(
    std::uint32_t universalFamilyIndex, std::span<const char*> deviceExtensions);

  using VmaDeleter = std::function<void(VmaAllocator_T*)>;
  std::unique_ptr<VmaAllocator_T, VmaDeleter> CreateVmaAllocator();
  
  vk::UniqueCommandPool CreateCommandPool();

private:
  std::unique_ptr<ShaderProgramManager> m_shaderProgramManager;
  std::unique_ptr<DescriptorSetLayoutManager> m_descriptorSetLayoutManager;

  std::uint32_t m_universalFamilyIndex;
  vk::Queue m_universalQueue{};

private:
  std::uint32_t m_maxFramesInFlight = 1;

private:
  vk::UniqueInstance m_instance;
  vk::PhysicalDevice m_physicalDevice;
  vk::UniqueDevice m_device;
  std::unique_ptr<VmaAllocator_T, VmaDeleter> m_allocator;
  vk::UniqueCommandPool m_commandPool;
};
} // namespace tide::render_system::vulkan
