#include <ImGuiRenderUtils.hpp>

namespace tide::render_system::imgui_utils
{
void SetImGuiRender(
  tide::render_system::vulkan::VulkanContext& vulkanContext, ImGuiContext* imGuiContext)
{
//   m_device = info.device;

//   std::array<vk::DescriptorPoolSize, 3> poolSize = {
//     vk::DescriptorPoolSize(vk::DescriptorType::eUniformBuffer, 100),
//     vk::DescriptorPoolSize(vk::DescriptorType::eStorageBuffer, 100),
//     vk::DescriptorPoolSize(vk::DescriptorType::eCombinedImageSampler, 100)};
//   vk::DescriptorPoolCreateInfo poolInfo{
//     .flags = vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet,
//     .maxSets = 100,
//     .poolSizeCount = poolSize.size(),
//     .pPoolSizes = poolSize.data()};
//   m_descriptorPool = m_device.createDescriptorPoolUnique(poolInfo);

//   VkFormat formatAttachment = VK_FORMAT_R8G8B8A8_SRGB;

//   ImGui_ImplVulkan_InitInfo initInfo{
//     .Instance = info.instance,
//     .PhysicalDevice = info.physicalDevice,
//     .Device = info.device,
//     .QueueFamily = 0,
//     .Queue = info.queue,
//     .DescriptorPool = m_descriptorPool.get(),
//     .DescriptorPoolSize = 0,
//     .MinImageCount = 2,
//     .ImageCount = 2,
//     .PipelineCache = VK_NULL_HANDLE,
//     .PipelineInfoMain = {ImGui_ImplVulkan_PipelineInfo{
//       .RenderPass = VK_NULL_HANDLE,
//       .Subpass = 0,
//       .MSAASamples = VkSampleCountFlagBits::VK_SAMPLE_COUNT_1_BIT,
//       .PipelineRenderingCreateInfo =
//         VkPipelineRenderingCreateInfoKHR{
//           .sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO,
//           .pNext = nullptr,
//           .viewMask = 0,
//           .colorAttachmentCount = 1,
//           .pColorAttachmentFormats = &formatAttachment,
//           .depthAttachmentFormat = {},
//           .stencilAttachmentFormat = {},
//         }}},
//     .UseDynamicRendering = true,
//     .Allocator = nullptr,
//     .CheckVkResultFn = nullptr,
//     .MinAllocationSize = 0,
//   };

//   ImGui_ImplVulkan_Init(&initInfo);

//   IMGUI_CHECKVERSION();
}
} // namespace tide::render_system::imgui_utils
