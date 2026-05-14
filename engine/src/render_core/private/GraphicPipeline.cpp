#include <GraphicPipeline.hpp>
#include <spdlog/spdlog.h>
namespace tide::render_system::vulkan
{
void GraphicPipeline::Init(const InitInfo& info)
{
  vk::PipelineVertexInputStateCreateInfo vertexInputInfo{
    .vertexBindingDescriptionCount = static_cast<std::uint32_t>(info.vertexDescriptions.size()),
    .pVertexBindingDescriptions = info.vertexDescriptions.data(),
    .vertexAttributeDescriptionCount =
      static_cast<std::uint32_t>(info.attributeDescriptions.size()),
    .pVertexAttributeDescriptions = info.attributeDescriptions.data()};

  vk::PipelineInputAssemblyStateCreateInfo inputAssembly{
    .topology = vk::PrimitiveTopology::eTriangleList};

  std::vector dynamicStates = {vk::DynamicState::eViewport, vk::DynamicState::eScissor};
  vk::PipelineDynamicStateCreateInfo dynamicState{
    .dynamicStateCount = static_cast<uint32_t>(dynamicStates.size()),
    .pDynamicStates = dynamicStates.data()};

  vk::Viewport viewport{
    0.0f,
    0.0f,
    static_cast<float>(info.extent.width),
    static_cast<float>(info.extent.height),
    0.0f,
    1.0f};

  vk::Rect2D scissor{.offset = {0, 0}, .extent = info.extent};
  vk::PipelineViewportStateCreateInfo viewportState{
    .viewportCount = 1, .pViewports = &viewport, .scissorCount = 1, .pScissors = &scissor};

  vk::PipelineRasterizationStateCreateInfo rasterizer{
    .depthClampEnable = vk::False,
    .rasterizerDiscardEnable = vk::False,
    .polygonMode = info.polygonMode,
    .cullMode = vk::CullModeFlagBits::eBack,
    .frontFace = vk::FrontFace::eClockwise,
    .depthBiasEnable = vk::False,
    .depthBiasSlopeFactor = 1.0f,
    .lineWidth = 1.0f};

  vk::PipelineMultisampleStateCreateInfo multisampling{
    .rasterizationSamples = vk::SampleCountFlagBits::e1, .sampleShadingEnable = vk::False};

  vk::PipelineColorBlendAttachmentState colorBlendAttachment{
    .blendEnable = vk::False,
    .colorWriteMask = vk::ColorComponentFlagBits::eR | vk::ColorComponentFlagBits::eG |
      vk::ColorComponentFlagBits::eB | vk::ColorComponentFlagBits::eA};

  colorBlendAttachment.blendEnable = vk::True;
  colorBlendAttachment.srcColorBlendFactor = vk::BlendFactor::eSrcAlpha;
  colorBlendAttachment.dstColorBlendFactor = vk::BlendFactor::eOneMinusSrcAlpha;
  colorBlendAttachment.colorBlendOp = vk::BlendOp::eAdd;
  colorBlendAttachment.srcAlphaBlendFactor = vk::BlendFactor::eOne;
  colorBlendAttachment.dstAlphaBlendFactor = vk::BlendFactor::eZero;
  colorBlendAttachment.alphaBlendOp = vk::BlendOp::eAdd;

  vk::PipelineColorBlendStateCreateInfo colorBlending{
    .logicOpEnable = vk::False,
    .logicOp = vk::LogicOp::eCopy,
    .attachmentCount = 1,
    .pAttachments = &colorBlendAttachment};

  vk::PipelineLayoutCreateInfo pipelineLayoutInfo{
    .setLayoutCount = static_cast<std::uint32_t>(info.descriptorSetLayouts.size()),
    .pSetLayouts = info.descriptorSetLayouts.data(),
    .pushConstantRangeCount = static_cast<std::uint32_t>(info.pushConstantRanges.size()),
    .pPushConstantRanges = info.pushConstantRanges.data()};
  m_pipelineLayout = info.device.createPipelineLayoutUnique(pipelineLayoutInfo);

  vk::PipelineRenderingCreateInfo pipelineRenderingCreateInfo{
    .colorAttachmentCount = static_cast<std::uint32_t>(info.colorFormats.size()),
    .pColorAttachmentFormats = info.colorFormats.data(),
    .depthAttachmentFormat = info.depthFormat};

  vk::GraphicsPipelineCreateInfo pipelineInfo{
    .pNext = &pipelineRenderingCreateInfo,
    .stageCount = static_cast<std::uint32_t>(info.stages.size()),
    .pStages = info.stages.data(),
    .pVertexInputState = &vertexInputInfo,
    .pInputAssemblyState = &inputAssembly,
    .pViewportState = &viewportState,
    .pRasterizationState = &rasterizer,
    .pMultisampleState = &multisampling,
    .pDepthStencilState = &info.depthStensil,
    .pColorBlendState = &colorBlending,
    .pDynamicState = &dynamicState,
    .layout = m_pipelineLayout.get(),
    .renderPass = nullptr};

  pipelineInfo.basePipelineHandle = VK_NULL_HANDLE;
  pipelineInfo.basePipelineIndex = -1;

  m_pipeline = info.device.createGraphicsPipelineUnique(nullptr, pipelineInfo).value;
}

} // namespace tide::render_system::vulkan
