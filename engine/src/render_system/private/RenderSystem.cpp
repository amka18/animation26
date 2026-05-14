#include "Buffer.hpp"
#include "DescriptorSetLayoutManager.hpp"
#include "DescriptorSets.hpp"
#include "GraphicPipeline.hpp"
#include "Sampler.hpp"
#include "SwapChain.hpp"
#include "VulkanContext.hpp"
#include "vulkan/vulkan.hpp"
#include <RenderSystem.hpp>
#include <Camera.hpp>

namespace tide::render_system
{

RenderSystem* g_renderSystem = nullptr;

RenderSystem::RenderSystem(const CreateInfo& info)
  : m_maxFramesInFlight(info.maxFramesInFlight)
  , m_depthImage(std::make_unique<vulkan::Image>())
  , m_mainPipeline(std::make_unique<vulkan::GraphicPipeline>())
  , m_editorPipeline(std::make_unique<vulkan::GraphicPipeline>())

  , m_perFrameCommandBuffers(std::make_unique<vulkan::PerFrameCommandBuffers>())
{
  // setup vulkan context
  // create vulkan instance
  auto instanceExtensions = core::g_platformSystem->GetVulkanInstanceExtensions();
  instanceExtensions.push_back(vk::EXTDebugUtilsExtensionName);
  m_vulkanContext = std::make_unique<vulkan::VulkanContext>(vulkan::VulkanContext::CreateInfo{
    .appName = "animation", .appVersion = 1, .instanceExtensions = instanceExtensions});

  // create logical device for render
  std::vector<const char*> deviceExtensions = {vk::KHRSwapchainExtensionName};
  auto surface = core::g_mainWindow->GetVulkanSurface(m_vulkanContext.get()->GetVkInstance());
  m_vulkanContext->SetupRenderingDevice(
    vulkan::VulkanContext::SetupRenderingDeviceInfo{
      .surface = surface,
      .maxFramesInFlight = m_maxFramesInFlight,
      .deviceExtensions = deviceExtensions});

  vk::Device vkDevice = m_vulkanContext->GetVkDevice();

  m_frameIndex = 0;

  m_resolution = info.resolution;

  m_swapChain = std::make_unique<vulkan::SwapChain>(vulkan::SwapChain::CreateInfo{
    .extent = {m_resolution.x, m_resolution.y},
    .presentMode = vk::PresentModeKHR::eFifo,
    .instance = m_vulkanContext->GetVkInstance(),
    .surface = std::move(surface),
    .physicalDevice = m_vulkanContext->GetVkPhysicalDevice(),
    .device = vkDevice,
    .presentQueue = m_vulkanContext->GetVkUniversalQueue(),
    .vsync = true});

  m_perFrameCommandBuffers->Init(
    vulkan::PerFrameCommandBuffers::InitInfo{
      .numFramesInFlight = m_maxFramesInFlight,
      .commandPool = m_vulkanContext->GetVkCommandPool(),
      .device = vkDevice});

  m_perFrameFences = std::make_unique<vulkan::PerFrameFences>(vulkan::PerFrameFences::CreateInfo{
    .numFramesInFlight = m_maxFramesInFlight, .device = vkDevice});

  m_gpuLoader = std::make_unique<render_core::GpuUploader>(render_core::GpuUploader::CreateInfo{
    .stagingBufferSizeBytes = 4096 * 4096 * 4,
    .transferQueue = m_vulkanContext->GetVkUniversalQueue(),
    .commandPool = m_vulkanContext->GetVkCommandPool(),
    .allocator = m_vulkanContext->GetBufferAllocator(),
    .device = vkDevice});

  m_gpuBufferManager = std::make_unique<GpuBufferManager>(
    GpuBufferManager::CreateInfo{.vulkanContext = *m_vulkanContext.get()});

  m_vulkanContext->GetShaderProgramManager().CreateProgram(
    "main_program",
    core::g_fileManager->GetEngineShaderDir() / "main.vert.spv",
    core::g_fileManager->GetEngineShaderDir() / "main.frag.spv");

  vulkan::DescriptorSetLayoutManager& descriptorSetLayoutManager =
    m_vulkanContext->GetDescriptorSetLayoutManager();

  descriptorSetLayoutManager.CreateLayout(
    "transforms_layout",
    {vk::DescriptorSetLayoutBinding(
      0, vk::DescriptorType::eStorageBuffer, 1, vk::ShaderStageFlagBits::eVertex, nullptr)});

  descriptorSetLayoutManager.CreateLayout(
    "bone_matrices_layout",
    {vk::DescriptorSetLayoutBinding(
      0, vk::DescriptorType::eStorageBuffer, 1, vk::ShaderStageFlagBits::eVertex, nullptr)});

  descriptorSetLayoutManager.CreateLayout(
    "materials_layout",
    {vk::DescriptorSetLayoutBinding(
      0, vk::DescriptorType::eStorageBuffer, 1, vk::ShaderStageFlagBits::eFragment, nullptr)});

  descriptorSetLayoutManager.CreateLayout(
    "bindless_layout",
    {vk::DescriptorSetLayoutBinding(
      0,
      vk::DescriptorType::eCombinedImageSampler,
      MAX_BINDLESS_TEXTURE,
      vk::ShaderStageFlagBits::eFragment,
      nullptr)});

  m_descriptorSets.Init(vulkan::DescriptorSets::InitInfo{.device = vkDevice});

  m_descriptorSets.CreateDescriptorSet(
    0, descriptorSetLayoutManager.GetVkLayout("transforms_layout"));

  m_descriptorSets.CreateDescriptorSet(
    1, descriptorSetLayoutManager.GetVkLayout("bone_matrices_layout"));

  m_descriptorSets.CreateDescriptorSet(
    2, descriptorSetLayoutManager.GetVkLayout("materials_layout"));

  m_descriptorSets.CreateDescriptorSet(
    3, descriptorSetLayoutManager.GetVkLayout("bindless_layout"));

  m_depthImage->Init(
    render_system::vulkan::Image::InitInfo{
      .type = vk::ImageType::e2D,
      .format = vk::Format::eD32Sfloat,
      .extent = {m_swapChain->GetVkExtent().width, m_swapChain->GetVkExtent().height, 1},
      .arrayLayers = 1,
      .mipLevels = 1,
      .tiling = vk::ImageTiling::eOptimal,
      .sampleFlags = vk::SampleCountFlagBits::e1,
      .imageUsage = vk::ImageUsageFlagBits::eDepthStencilAttachment,
      .sharingMode = vk::SharingMode::eExclusive,
      .memoryUsage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
      .allocationCreate = 0,
      .allocator = m_vulkanContext->GetBufferAllocator(),
      .device = vkDevice});

  m_mainPipeline->Init(
    vulkan::GraphicPipeline::InitInfo{
      .vertexDescriptions = Vertex::GetBindingDescriptions(),
      .attributeDescriptions = Vertex::GetAttributeBindingDescriptions(),
      .stages = m_vulkanContext->GetShaderProgramManager().GetVkShaderStages("main_program"),
      .extent = m_swapChain->GetVkExtent(),
      .polygonMode = vk::PolygonMode::eFill,
      .colorFormats = {m_swapChain->GetVkFormat()},
      .colorBlendings = {},
      .depthFormat = vk::Format::eD32Sfloat,
      .depthStensil =
        vk::PipelineDepthStencilStateCreateInfo{
          .flags = {},
          .depthTestEnable = vk::True,
          .depthWriteEnable = vk::True,
          .depthCompareOp = vk::CompareOp::eLess,
          .depthBoundsTestEnable = vk::False,
          .stencilTestEnable = vk::False},
      .pushConstantRanges = {vk::PushConstantRange{
        .stageFlags = vk::ShaderStageFlagBits::eVertex,
        .offset = 0,
        .size = sizeof(MainPushConstant)}},
      .descriptorSetLayouts =
        {descriptorSetLayoutManager.GetVkLayout("transforms_layout"),
         descriptorSetLayoutManager.GetVkLayout("bone_matrices_layout"),
         descriptorSetLayoutManager.GetVkLayout("materials_layout"),
         descriptorSetLayoutManager.GetVkLayout("bindless_layout")},
      .device = vkDevice});

  // create default sampler
  m_samplers.reserve(10);
  CreateSampler();
  // assert();

  InitBuffers();

  m_descriptorSets.WriteDescriptorSet(
    0,
    0,
    vulkan::DescriptorSets::BufferBinding{
      .size = sizeof(glm::mat4) * 1000,
      .bufferType = vk::DescriptorType::eStorageBuffer,
      .vkBuffer = m_transformsBuf.GetVkBuffer()});

  m_descriptorSets.WriteDescriptorSet(
    1,
    0,
    vulkan::DescriptorSets::BufferBinding{
      .size = sizeof(glm::mat4) * 1000,
      .bufferType = vk::DescriptorType::eStorageBuffer,
      .vkBuffer = m_boneMatricesBuf.GetVkBuffer()});

  m_descriptorSets.WriteDescriptorSet(
    2,
    0,
    vulkan::DescriptorSets::BufferBinding{
      .size = sizeof(std::uint32_t) * 2000,
      .bufferType = vk::DescriptorType::eStorageBuffer,
      .vkBuffer = m_materialsBuf.GetVkBuffer()});
}


// CREATE AND LOAD MODEL

RenderSystem::RenderObjectInfo RenderSystem::CreateRenderObject(const ModelAsset& modelDesc)
{
  // load materials
  std::uint32_t firstMaterialID = m_materials.size();

  for (const auto& materialDesc : modelDesc.materialDescs)
  {
    const ModelAsset::MaterialDesc::TextureDesc& textureDesc = materialDesc.textureDesc;

    if (!materialDesc.textureDesc.imageData.empty())
    {
      CreateMaterial(textureDesc.size.x, textureDesc.size.y, textureDesc.imageData);
    }
    else
    {
      CreateMaterial(materialDesc.color);
    }
  }

  // load vertex data
  std::span<const std::byte> vertexData(
    modelDesc.buffer.data(), modelDesc.vertexDescription.sizeBytes);

  std::uint32_t firstVertexInd = m_gpuBufferManager->LoadVertices(*m_gpuLoader, vertexData);

  // load index data
  std::span<const std::byte> indexData(
    modelDesc.buffer.data() + modelDesc.indexDescription.offsetBytes,
    modelDesc.indexDescription.sizeBytes);

  std::uint32_t firstIndexInd = m_gpuBufferManager->LoadIndices(*m_gpuLoader, indexData);

  // load geometry data (meshes)
  std::uint32_t firstMeshID = m_meshes.size();

  for (const auto& meshDesc : modelDesc.meshDescs)
  {
    m_meshes.push_back(
      {meshDesc.indexCount,
       meshDesc.firstIndex + firstIndexInd,
       meshDesc.firstVertex + firstVertexInd});
  };

  // TO DO save cache

  // load bones
  std::uint32_t firstBoneID = m_boneMatrices.size();

  for (std::uint32_t boneInd = 0; boneInd < modelDesc.boneDescs.size(); boneInd++)
  {
    m_boneMatrices.push_back(glm::mat4(1.0));
  }

  // create instances
  std::uint32_t firstInstanceID = m_instances.size();
  std::uint32_t firstTransformID = m_transforms.size();

  std::vector<std::uint32_t> instanceIDs;

  for (std::uint32_t meshAttachmentInd = 0; meshAttachmentInd < modelDesc.meshAttachmentDescs.size();
       meshAttachmentInd++)
  {

    m_transforms.push_back(glm::mat4(1.0));

    m_instances.push_back(
      {.meshID = firstMeshID + modelDesc.meshAttachmentDescs[meshAttachmentInd].meshDescID,
       .transformID = firstTransformID + meshAttachmentInd,
       .materialID = firstMaterialID +
         modelDesc.meshAttachmentDescs[modelDesc.meshAttachmentDescs[meshAttachmentInd].meshDescID]
           .meshDescID,
       .boneMatOffset = firstBoneID});
  }

  return RenderSystem::RenderObjectInfo{firstInstanceID, firstTransformID, firstBoneID};
}

std::uint32_t RenderSystem::CreateSampler()
{
  std::uint32_t samplerID = m_samplers.size();

  vulkan::Sampler& defaultSampler = m_samplers.emplace_back();
  defaultSampler.Init(vulkan::Sampler::InitInfo{.device = m_vulkanContext->GetVkDevice()});

  return samplerID;
}

std::uint32_t RenderSystem::CreateMaterial(
  std::uint32_t width, std::uint32_t height, std::span<const std::byte> imageData)
{
  std::uint32_t imageID = m_images.size();

  m_images.push_back(std::move(m_gpuLoader->UploadToImage(width, height, imageData)));

  std::uint32_t materialID = m_materials.size();

  m_materials.push_back({imageID});

  m_descriptorSets.WriteDescriptorSet(
    3, imageID, {{m_images[imageID].GetVkView(), m_samplers[0].GetVkSampler()}});

  std::uint32_t* materialsPoint = static_cast<std::uint32_t*>(m_materialsBuf.MapMemory());

  materialsPoint[materialID] = imageID;
  // memcpy(transformsPoint + transferID, &newTransform, sizeof(glm::mat4));
  m_materialsBuf.UnmapMemory();

  return materialID;
}

std::uint32_t RenderSystem::CreateMaterial(glm::u8vec4 color)
{
  std::uint32_t imageID = m_images.size();

  std::span<std::byte> imageData(reinterpret_cast<std::byte*>(&color), sizeof(glm::u8vec4));

  m_images.push_back(std::move(m_gpuLoader->UploadToImage(1, 1, imageData)));

  std::uint32_t materialID = m_materials.size();

  m_materials.push_back({imageID});

  m_descriptorSets.WriteDescriptorSet(
    3, imageID, {{m_images[imageID].GetVkView(), m_samplers[0].GetVkSampler()}});

  std::uint32_t* materialsPoint = static_cast<std::uint32_t*>(m_materialsBuf.MapMemory());

  materialsPoint[materialID] = imageID;
  // memcpy(transformsPoint + transferID, &newTransform, sizeof(glm::mat4));
  m_materialsBuf.UnmapMemory();

  return materialID;
}

void RenderSystem::InitPipelines()
{
  vulkan::DescriptorSetLayoutManager& descriptorSetLayoutManager =
    m_vulkanContext->GetDescriptorSetLayoutManager();

  vk::Device vkDevice = m_vulkanContext->GetVkDevice();

  // base pipeline
  m_mainPipeline->Init(
    vulkan::GraphicPipeline::InitInfo{
      .vertexDescriptions = Vertex::GetBindingDescriptions(),
      .attributeDescriptions = Vertex::GetAttributeBindingDescriptions(),
      .stages = m_vulkanContext->GetShaderProgramManager().GetVkShaderStages("main_program"),
      .extent = m_swapChain->GetVkExtent(),
      .polygonMode = vk::PolygonMode::eFill,
      .colorFormats = {m_swapChain->GetVkFormat()},
      .colorBlendings = {},
      .depthFormat = vk::Format::eD32Sfloat,
      .depthStensil =
        vk::PipelineDepthStencilStateCreateInfo{
          .flags = {},
          .depthTestEnable = vk::True,
          .depthWriteEnable = vk::True,
          .depthCompareOp = vk::CompareOp::eLess,
          .depthBoundsTestEnable = vk::False,
          .stencilTestEnable = vk::False},
      .pushConstantRanges = {vk::PushConstantRange{
        .stageFlags = vk::ShaderStageFlagBits::eVertex,
        .offset = 0,
        .size = sizeof(MainPushConstant)}},
      .descriptorSetLayouts =
        {descriptorSetLayoutManager.GetVkLayout("transforms_layout"),
         descriptorSetLayoutManager.GetVkLayout("bone_matrices_layout"),
         descriptorSetLayoutManager.GetVkLayout("materials_layout"),
         descriptorSetLayoutManager.GetVkLayout("bindless_layout")},
      .device = vkDevice});

  // editor pipeline
  // m_mainPipeline->Init(
  //   vulkan::GraphicPipeline::InitInfo{
  //     .vertexDescriptions = Vertex::GetBindingDescriptions(),
  //     .attributeDescriptions = Vertex::GetAttributeBindingDescriptions(),
  //     .stages = m_vulkanContext->GetShaderProgramManager().GetVkShaderStages("main_program"),
  //     .extent = m_swapChain->GetVkExtent(),
  //     .polygonMode = vk::PolygonMode::eFill,
  //     .colorFormats = {m_swapChain->GetVkFormat()},
  //     .colorBlendings = {},
  //     .depthFormat = vk::Format::eUndefined,
  //     .depthStensil =
  //       vk::PipelineDepthStencilStateCreateInfo{
  //         .flags = {},
  //         .depthTestEnable = vk::False,
  //         .depthWriteEnable = vk::False,
  //         .depthCompareOp = vk::CompareOp::eAlways,
  //         .depthBoundsTestEnable = vk::False,
  //         .stencilTestEnable = vk::False},
  //     .pushConstantRanges = {vk::PushConstantRange{
  //       .stageFlags = vk::ShaderStageFlagBits::eVertex,
  //       .offset = 0,
  //       .size = sizeof(PushConstant)}},
  //     .descriptorSetLayouts =
  //       {descriptorSetLayoutManager.GetVkLayout("transforms_layout"),
  //        descriptorSetLayoutManager.GetVkLayout("bone_matrices_layout"),
  //        descriptorSetLayoutManager.GetVkLayout("materials_layout"),
  //        descriptorSetLayoutManager.GetVkLayout("bindless_layout")},
  //     .device = vkDevice});
}

void RenderSystem::InitBuffers()
{
  m_transformsBuf.Init(
    render_core::Buffer::InitInfo{
      .size = sizeof(glm::mat4) * 1000,
      .bufferUsage =
        vk::BufferUsageFlagBits::eStorageBuffer | vk::BufferUsageFlagBits::eTransferDst,
      .sharingMode = vk::SharingMode::eExclusive,
      .memoryUsage = VMA_MEMORY_USAGE_CPU_TO_GPU,
      .allocationCreate = VMA_ALLOCATION_CREATE_MAPPED_BIT,
      .allocator = m_vulkanContext->GetBufferAllocator()});

  m_boneMatricesBuf.Init(
    render_core::Buffer::InitInfo{
      .size = sizeof(glm::mat4) * 1000,
      .bufferUsage =
        vk::BufferUsageFlagBits::eStorageBuffer | vk::BufferUsageFlagBits::eTransferDst,
      .sharingMode = vk::SharingMode::eExclusive,
      .memoryUsage = VMA_MEMORY_USAGE_CPU_TO_GPU,
      .allocationCreate = VMA_ALLOCATION_CREATE_MAPPED_BIT,
      .allocator = m_vulkanContext->GetBufferAllocator()});

  m_materialsBuf.Init(
    render_core::Buffer::InitInfo{
      .size = sizeof(std::uint32_t) * 2000,
      .bufferUsage =
        vk::BufferUsageFlagBits::eStorageBuffer | vk::BufferUsageFlagBits::eTransferDst,
      .sharingMode = vk::SharingMode::eExclusive,
      .memoryUsage = VMA_MEMORY_USAGE_CPU_TO_GPU,
      .allocationCreate = VMA_ALLOCATION_CREATE_MAPPED_BIT,
      .allocator = m_vulkanContext->GetBufferAllocator()});
}

void RenderSystem::SetTransform(std::uint32_t instanceID, const glm::mat4& newTransform)
{
  assert(instanceID < m_instances.size());

  std::uint32_t transformID = m_instances[instanceID].transformID;

  m_transforms[transformID] = newTransform;

  glm::mat4* transformsPoint = static_cast<glm::mat4*>(m_transformsBuf.MapMemory());

  transformsPoint[transformID] = newTransform;
  // memcpy(transformsPoint + transferID, &newTransform, sizeof(glm::mat4));
  m_transformsBuf.UnmapMemory();
}

void RenderSystem::SetBoneMatrix(std::uint32_t boneMatrixID, const glm::mat4& newBoneMatrix)
{
  assert(boneMatrixID < m_boneMatrices.size());

  m_boneMatrices[boneMatrixID] = newBoneMatrix;

  glm::mat4* boneMatrixPoint = static_cast<glm::mat4*>(m_boneMatricesBuf.MapMemory());

  boneMatrixPoint[boneMatrixID] = newBoneMatrix;
  // memcpy(transformsPoint + transferID, &newTransform, sizeof(glm::mat4));
  m_boneMatricesBuf.UnmapMemory();
}

void RenderSystem::SetImGuiContext(ImGuiContext* imGuiContext)
{
  ImGui::SetCurrentContext(imGuiContext);
}

void RenderSystem::ImGuiRender(
  ImDrawData* imGuiDrawData,
  vk::ImageView view,
  glm::uvec2 resolution,
  vk::CommandBuffer commandBuffer)
{
  // vk::ClearValue clearColor = vk::ClearValue(vk::ClearColorValue(0.0f, 0.0f, 0.0f, 1.0f));
  // vk::ClearColorValue colorValue = {{0.0f, 0.0f, 0.0f, 1.0f}};
  // vk::ClearValue clearValue = vk::ClearValue::setColor(std::array<float, 4>{0.0f, 0.0f,
  // 0.0f, 1.0f});
  // vk::ClearColorValue colorValue{};
  // colorValue.setFloat32({0.0f, 0.0f, 0.0f, 1.0f});
  vk::ClearValue clearColor(vk::ClearColorValue{std::array<float, 4>{0.0f, 0.0f, 0.0f, 1.0f}});

  vk::RenderingAttachmentInfo attachmentInfo = {
    .imageView = view,
    .imageLayout = vk::ImageLayout::eColorAttachmentOptimal,
    .loadOp = vk::AttachmentLoadOp::eLoad,
    .storeOp = vk::AttachmentStoreOp::eStore,
    .clearValue = clearColor};

  vk::RenderingInfo renderingInfo = {
    .renderArea = {.offset = {0, 0}, .extent = {resolution.x, resolution.y}},
    .layerCount = 1,
    .colorAttachmentCount = 1,
    .pColorAttachments = &attachmentInfo};

  commandBuffer.beginRendering(renderingInfo);
  ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), commandBuffer);
  commandBuffer.endRendering();
}

void RenderSystem::Render(ImDrawData* imGuiDrawData)
{
  std::uint32_t frameIndex = m_frameIndex;

  m_perFrameFences->Wait(frameIndex);

  vulkan::SwapChain& swapChain = *m_swapChain;

  auto
    [receivedImageResult, image, view, extent, presentCompleteSemaphore, renderFinishedSemaphore] =
      swapChain.AcquireNextImageKHR();
  if (m_recreateSwapChainFlag || receivedImageResult == vk::Result::eErrorOutOfDateKHR)
  {
    RecreateSwapChain();
    return;
  }
  else
  {
    assert(receivedImageResult == vk::Result::eSuccess);
  }

  m_perFrameFences->Reset(frameIndex);

  vk::CommandBuffer commandBuffer = m_perFrameCommandBuffers->GetVkCommandBuffer(frameIndex);

  commandBuffer.begin(vk::CommandBufferBeginInfo());

  vulkan::VulkanTools::SetImageBarrier(
    image,
    commandBuffer,
    vk::ImageLayout::eUndefined,
    vk::ImageLayout::eColorAttachmentOptimal,
    {},
    vk::AccessFlagBits2::eColorAttachmentWrite,
    vk::PipelineStageFlagBits2::eColorAttachmentOutput,
    vk::PipelineStageFlagBits2::eColorAttachmentOutput,
    vk::ImageAspectFlagBits::eColor);

  vulkan::VulkanTools::SetImageBarrier(
    m_depthImage.get()->GetVkImage(),
    commandBuffer,
    vk::ImageLayout::eUndefined,
    vk::ImageLayout::eDepthAttachmentOptimal,
    vk::AccessFlagBits2::eDepthStencilAttachmentWrite,
    vk::AccessFlagBits2::eDepthStencilAttachmentWrite,
    vk::PipelineStageFlagBits2::eEarlyFragmentTests |
      vk::PipelineStageFlagBits2::eLateFragmentTests,
    vk::PipelineStageFlagBits2::eEarlyFragmentTests |
      vk::PipelineStageFlagBits2::eLateFragmentTests,
    vk::ImageAspectFlagBits::eDepth);

  {
    vk::ClearValue clearColor(vk::ClearColorValue{std::array<float, 4>{0.0f, 0.0f, 0.0f, 1.0f}});
    std::vector<vk::RenderingAttachmentInfo> colorAttachments = {
      {.imageView = view,
       .imageLayout = vk::ImageLayout::eColorAttachmentOptimal,
       .loadOp = vk::AttachmentLoadOp::eClear,
       .storeOp = vk::AttachmentStoreOp::eStore,
       .clearValue = clearColor}};

    // vk::ClearValue clearDepth = vk::ClearDepthStencilValue(1.0f, 0);
    // vk::ClearValue clearDepth(vk::ClearDepthStencilValue{std::array<float, 2>{1.0f, 0}});
    // vk::ClearValue clearDepth = vk::ClearValue::setDepthStencil({1.0f, 0});
    // vk::ClearValue clearDepth(vk::ClearDepthStencilValue{1.0f, 0});
    // vk::ClearValue clearDepth(vk::ClearDepthStencilValue{1.0f, 0});
    vk::RenderingAttachmentInfo depthAttachmentInfo = {
      .imageView = m_depthImage->GetVkView(vk::ImageAspectFlagBits::eDepth),
      .imageLayout = vk::ImageLayout::eDepthAttachmentOptimal,
      .loadOp = vk::AttachmentLoadOp::eClear,
      .storeOp = vk::AttachmentStoreOp::eDontCare,
      .clearValue = {std::array<float, 4>{1.0f, 0.0f}}};

    vk::RenderingInfo renderingInfo = {
      .renderArea = {.offset = {0, 0}, .extent = extent},
      .layerCount = 1,
      .colorAttachmentCount = static_cast<std::uint32_t>(colorAttachments.size()),
      .pColorAttachments = colorAttachments.data(),
      .pDepthAttachment = &depthAttachmentInfo};


    commandBuffer.beginRendering(renderingInfo);

    commandBuffer.bindPipeline(vk::PipelineBindPoint::eGraphics, m_mainPipeline->GetVkPipeline());

    commandBuffer.bindVertexBuffers(0, m_gpuBufferManager->GetVkVertexBuffer(), {0});
    commandBuffer.bindIndexBuffer(
      m_gpuBufferManager->GetVkIndexBuffer(), 0, vk::IndexType::eUint16);

    commandBuffer.bindDescriptorSets(
      vk::PipelineBindPoint::eGraphics,
      m_mainPipeline->GetVkPipelineLayout(),
      0,
      {m_descriptorSets.GetVkDescriptorSet(0),
       m_descriptorSets.GetVkDescriptorSet(1),
       m_descriptorSets.GetVkDescriptorSet(2),
       m_descriptorSets.GetVkDescriptorSet(3)},
      nullptr);

    commandBuffer.setViewport(
      0,
      vk::Viewport(
        0.0f,
        0.0f,
        static_cast<float>(extent.width),
        static_cast<float>(extent.height),
        0.0f,
        1.0f));
    commandBuffer.setScissor(0, vk::Rect2D(vk::Offset2D(0, 0), extent));

    for (const auto& instance : m_instances)
    {
      m_mainPushConstant.projView = core::g_mainCamera->GetProjViewMatrix();
      m_mainPushConstant.instanceData = instance;

      commandBuffer.pushConstants(
        m_mainPipeline->GetVkPipelineLayout(),
        vk::ShaderStageFlagBits::eVertex,
        0,
        sizeof(MainPushConstant),
        &m_mainPushConstant);

      std::uint32_t meshID = instance.meshID;

      commandBuffer.drawIndexed(
        m_meshes[meshID].indexCount,
        1,
        m_meshes[meshID].firstIndex,
        m_meshes[meshID].firstVertex,
        0);
    }

    commandBuffer.endRendering();
  }

  if (imGuiDrawData)
  {
    ImGuiRender(imGuiDrawData, view, m_resolution, commandBuffer);
  }

  vulkan::VulkanTools::SetImageBarrier(
    image,
    commandBuffer,
    vk::ImageLayout::eColorAttachmentOptimal,
    vk::ImageLayout::ePresentSrcKHR,
    vk::AccessFlagBits2::eColorAttachmentWrite,
    {},
    vk::PipelineStageFlagBits2::eColorAttachmentOutput,
    vk::PipelineStageFlagBits2::eBottomOfPipe,
    vk::ImageAspectFlagBits::eColor);

  vulkan::VulkanTools::SetImageBarrier(
    m_depthImage.get()->GetVkImage(),
    commandBuffer,
    vk::ImageLayout::eDepthAttachmentOptimal,
    vk::ImageLayout::eDepthAttachmentOptimal,
    vk::AccessFlagBits2::eDepthStencilAttachmentWrite,
    {},
    vk::PipelineStageFlagBits2::eLateFragmentTests,
    vk::PipelineStageFlagBits2::eBottomOfPipe,
    vk::ImageAspectFlagBits::eDepth);

  commandBuffer.end();

  vk::PipelineStageFlags waitDestinationStageMask(
    vk::PipelineStageFlagBits::eColorAttachmentOutput);
  const vk::SubmitInfo submitInfo{
    .waitSemaphoreCount = 1,
    .pWaitSemaphores = &presentCompleteSemaphore,
    .pWaitDstStageMask = &waitDestinationStageMask,
    .commandBufferCount = 1,
    .pCommandBuffers = &commandBuffer,
    .signalSemaphoreCount = 1,
    .pSignalSemaphores = &renderFinishedSemaphore};

  m_vulkanContext->GetVkUniversalQueue().submit(
    submitInfo, m_perFrameFences->GetVkFence(frameIndex));

  vk::Result presentResult = swapChain.Present();
  if (
    (presentResult == vk::Result::eSuboptimalKHR) ||
    (presentResult == vk::Result::eErrorOutOfDateKHR) || m_recreateSwapChainFlag)
  {
    RecreateSwapChain();
  }
  else
  {
    assert(presentResult == vk::Result::eSuccess);
  }

  m_frameIndex = (frameIndex + 1) % m_maxFramesInFlight;
}

void RenderSystem::SetResolution(glm::uvec2 resolution)
{
  spdlog::info("render_system: set resolution");
  m_resolution = resolution;

  m_recreateSwapChainFlag = true;
}

void RenderSystem::RecreateSwapChain()
{
  spdlog::info("render system: recreate swapchain");
  vulkan::SwapChain& swapChain = *m_swapChain;
  swapChain.RecreateSwapChain(
    vulkan::SwapChain::RecreateInfo{.extent = {m_resolution.x, m_resolution.y}});

  m_depthImage.reset();
  m_depthImage = std::make_unique<vulkan::Image>();
  m_depthImage->Init(
    render_system::vulkan::Image::InitInfo{
      .type = vk::ImageType::e2D,
      .format = vk::Format::eD32Sfloat,
      .extent = {swapChain.GetVkExtent().width, swapChain.GetVkExtent().height, 1},
      .arrayLayers = 1,
      .mipLevels = 1,
      .tiling = vk::ImageTiling::eOptimal,
      .sampleFlags = vk::SampleCountFlagBits::e1,
      .imageUsage = vk::ImageUsageFlagBits::eDepthStencilAttachment,
      .sharingMode = vk::SharingMode::eExclusive,
      .memoryUsage = VMA_MEMORY_USAGE_AUTO,
      .allocationCreate = VMA_MEMORY_USAGE_GPU_ONLY,
      .allocator = m_vulkanContext->GetBufferAllocator(),
      .device = m_vulkanContext->GetVkDevice()});

  m_recreateSwapChainFlag = false;
}

} // namespace tide::render_system
