#include "RenderSystem.hpp"
#include "backends/imgui_impl_vulkan.h"
#include <ImGuiModule.hpp>


namespace tide::imgui_module
{

PFN_vkVoidFunction VulkanLoaderFunction(const char* functionName, void* userData)
{
  vk::Instance* vkInstance = reinterpret_cast<vk::Instance*>(userData);
  return VULKAN_HPP_DEFAULT_DISPATCHER.vkGetInstanceProcAddr(*vkInstance, functionName);
}

ImGuiModule::ImGuiModule()
{
  m_imGuiContext = ImGui::CreateContext();
  ImGui::SetCurrentContext(m_imGuiContext);
}

void ImGuiModule::InitRender(tide::render_system::vulkan::VulkanContext& vulkanContext)
{
  m_instance = vulkanContext.GetVkInstance();
  m_device = vulkanContext.GetVkDevice();
  m_submitQueue = vulkanContext.GetVkUniversalQueue();

  std::array<vk::DescriptorPoolSize, 3> poolSize = {
    vk::DescriptorPoolSize(vk::DescriptorType::eUniformBuffer, 100),
    vk::DescriptorPoolSize(vk::DescriptorType::eStorageBuffer, 100),
    vk::DescriptorPoolSize(vk::DescriptorType::eCombinedImageSampler, 100)};
  vk::DescriptorPoolCreateInfo poolInfo{
    .flags = vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet,
    .maxSets = 100,
    .poolSizeCount = poolSize.size(),
    .pPoolSizes = poolSize.data()};
  m_descriptorPool = m_device.createDescriptorPoolUnique(poolInfo);

  VkFormat formatAttachment = VK_FORMAT_B8G8R8A8_SRGB;

  ImGui_ImplVulkan_InitInfo initInfo{
    .Instance = vulkanContext.GetVkInstance(),
    .PhysicalDevice = vulkanContext.GetVkPhysicalDevice(),
    .Device = vulkanContext.GetVkDevice(),
    .QueueFamily = vulkanContext.GetUniversalFamilyIndex(),
    .Queue = vulkanContext.GetVkUniversalQueue(),
    .DescriptorPool = m_descriptorPool.get(),
    .DescriptorPoolSize = 0,
    .MinImageCount = 2,
    .ImageCount = 2,
    .PipelineCache = VK_NULL_HANDLE,
    .PipelineInfoMain = {ImGui_ImplVulkan_PipelineInfo{
      .RenderPass = VK_NULL_HANDLE,
      .Subpass = 0,
      .MSAASamples = VkSampleCountFlagBits::VK_SAMPLE_COUNT_1_BIT,
      .PipelineRenderingCreateInfo =
        VkPipelineRenderingCreateInfoKHR{
          .sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO,
          .pNext = nullptr,
          .viewMask = 0,
          .colorAttachmentCount = 1,
          .pColorAttachmentFormats = &formatAttachment,
          .depthAttachmentFormat = {},
          .stencilAttachmentFormat = {},
        }}},
    .UseDynamicRendering = true,
    .Allocator = nullptr,
    .CheckVkResultFn = nullptr,
    .MinAllocationSize = 0,
  };

  ImGui_ImplVulkan_LoadFunctions(VK_VERSION_1_3, VulkanLoaderFunction, m_instance);
  ImGui_ImplVulkan_Init(&initInfo);

  IMGUI_CHECKVERSION();
}

void ImGuiModule::CleanupRender()
{
  vkQueueWaitIdle(m_submitQueue);
  ImGui_ImplVulkan_Shutdown();
}

ImGuiModule::~ImGuiModule()
{
  if (m_device)
  {
    m_device.waitIdle();
  }
  ImGui::DestroyContext();
}

} // namespace tide::imgui_module
