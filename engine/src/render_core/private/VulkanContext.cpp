#include "DescriptorSetLayoutManager.hpp"
#include "QueueFamilyIndices.hpp"
#include "spdlog/spdlog.h"
#include "vulkan/vulkan.hpp"
#include <VulkanContext.hpp>
#include <memory>

namespace tide::render_system::vulkan
{

VulkanContext::VulkanContext(const CreateInfo& info)
{
  m_instance = CreateInstance(info);
}

vk::UniqueInstance VulkanContext::CreateInstance(const CreateInfo& info)
{
  spdlog::info("create vulkan instance");
  // TO DO (hard coding information about engine)
  vk::ApplicationInfo appInfo{
    .pApplicationName = info.appName.c_str(),
    .applicationVersion = info.appVersion,
    .pEngineName = "Tidelands",
    .engineVersion = VK_MAKE_VERSION(1, 0, 0),
    .apiVersion = vk::ApiVersion14};

  // TO DO checking res
  // std::uint32_t supportExtCount = 0;
  // auto res = vk::enumerateInstanceExtensionProperties(nullptr, &supportExtCount, nullptr);
  // std::vector<vk::ExtensionProperties> exten;
  // res = vk::enumerateInstanceExtensionProperties(nullptr, &supportExtCount, exten.data());

  // TO DO cheking instance support
  std::vector<const char*> instanceExts(
    info.instanceExtensions.begin(), info.instanceExtensions.end());

#ifdef DEBUG_MODE
  const std::vector<char const*> validationLayers = {"VK_LAYER_KHRONOS_validation"};

  // TO DO check validation layer support
#else

#endif

  // TO DO no validation layer in release
  vk::InstanceCreateInfo createInfo{
    .pApplicationInfo = &appInfo,
    .enabledExtensionCount = static_cast<uint32_t>(instanceExts.size()),
    .ppEnabledExtensionNames = instanceExts.data()};


#ifdef DEBUG_MODE
  createInfo.setEnabledLayerCount(static_cast<uint32_t>(validationLayers.size()));
  createInfo.ppEnabledLayerNames = validationLayers.data();
#else

#endif

  // TO DO check res
  return vk::createInstanceUnique(createInfo);
}

void VulkanContext::SetupRenderingDevice(const SetupRenderingDeviceInfo& info)
{
  m_maxFramesInFlight = info.maxFramesInFlight;

  m_physicalDevice = SelectPhysicalDevice();

  QueueFamilyIndices queueFamilyIndices = QueueFamilyIndices(m_physicalDevice, info.surface);
  m_universalFamilyIndex = queueFamilyIndices.GetUniversal()[0];

  m_device = CreateLogicalDevice(m_universalFamilyIndex, info.deviceExtensions);

  m_universalQueue = m_device->getQueue(m_universalFamilyIndex, 0);

  m_descriptorSetLayoutManager = std::make_unique<DescriptorSetLayoutManager>(
    DescriptorSetLayoutManager::CreateInfo{.device = m_device.get()});

  m_shaderProgramManager = std::make_unique<ShaderProgramManager>(
    ShaderProgramManager::CreateInfo{.device = m_device.get()});

  m_allocator = CreateVmaAllocator();

  m_commandPool = CreateCommandPool();
}

vk::UniqueCommandPool VulkanContext::CreateCommandPool()
{
  vk::CommandPoolCreateInfo poolInfo{
    .flags = vk::CommandPoolCreateFlagBits::eResetCommandBuffer,
    .queueFamilyIndex = m_universalFamilyIndex};
  return m_device->createCommandPoolUnique(poolInfo);
}

vk::PhysicalDevice VulkanContext::SelectPhysicalDevice()
{
  spdlog::info("select physical device");

  vk::PhysicalDevice selectedDevice;
  std::vector<vk::PhysicalDevice> devices = m_instance.get().enumeratePhysicalDevices();

  if (devices.empty())
  {
    spdlog::error("No physical device with Vulkan support detected");
  }

  // TO DO
  for (const auto& device : devices)
  {
    vk::PhysicalDeviceProperties deviceProps = device.getProperties();
    vk::PhysicalDeviceFeatures deviceFeatures = device.getFeatures();

    if (deviceProps.deviceType == vk::PhysicalDeviceType::eDiscreteGpu)
    {
      // TO DO function of scope device
      // TO DO проверка очередей поддерживаемых
      selectedDevice = device;
    }
    break;
  }
  return selectedDevice;
}

vk::UniqueDevice VulkanContext::CreateLogicalDevice(
  std::uint32_t universalFamilyIndex, std::span<const char*> deviceExtensions)
{
  spdlog::info("create logical device");

  auto features = m_physicalDevice.getFeatures2();
  vk::PhysicalDeviceVulkan13Features vulkan13Features;

  vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT extendedDynamicStateFeatures;


  VkPhysicalDeviceVulkan12Features features12{};
  features12.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES;
  features12.runtimeDescriptorArray = VK_TRUE;
  features12.descriptorIndexing = VK_TRUE;
  extendedDynamicStateFeatures.pNext = &features12;

  vulkan13Features.dynamicRendering = vk::True;
  vulkan13Features.synchronization2 = vk::True;
  extendedDynamicStateFeatures.extendedDynamicState = vk::True;
  vulkan13Features.pNext = &extendedDynamicStateFeatures;

  features.pNext = &vulkan13Features;

  float queuePriority = 0.5f;
  vk::DeviceQueueCreateInfo deviceQueueCreateInfo{
    .queueFamilyIndex = universalFamilyIndex, .queueCount = 1, .pQueuePriorities = &queuePriority};

  vk::DeviceCreateInfo deviceCreateInfo{
    .pNext = &features, .queueCreateInfoCount = 1, .pQueueCreateInfos = &deviceQueueCreateInfo};
  deviceCreateInfo.enabledExtensionCount = deviceExtensions.size();
  deviceCreateInfo.ppEnabledExtensionNames = deviceExtensions.data();

  return m_physicalDevice.createDeviceUnique(deviceCreateInfo);
}

std::unique_ptr<VmaAllocator_T, VulkanContext::VmaDeleter> VulkanContext::CreateVmaAllocator()
{
  VmaAllocator vmaAllocator;
  VmaAllocatorCreateInfo allocatorInfo = {};
  allocatorInfo.physicalDevice = m_physicalDevice;
  allocatorInfo.device = m_device.get();
  allocatorInfo.instance = m_instance.get();
  allocatorInfo.flags = 0;
  vmaCreateAllocator(&allocatorInfo, &vmaAllocator);
  return std::unique_ptr<VmaAllocator_T, VmaDeleter>(
    vmaAllocator, VmaDeleter([](VmaAllocator_T* allocator) {
      if (allocator)
      {
        vmaDestroyAllocator(allocator);
      }
    }));
}
} // namespace tide::render_system::vulkan
