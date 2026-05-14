#pragma once
#include <render_core/export.hpp>

#define VULKAN_HPP_NO_CONSTRUCTORS
#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#include <vulkan/vulkan.hpp>

namespace tide::render_system::vulkan
{
class VULKAN_CONTEXT_API GraphicPipeline final
{
public:
  GraphicPipeline() = default;

  GraphicPipeline(const GraphicPipeline&) = delete;
  GraphicPipeline& operator=(const GraphicPipeline&) = delete;

  GraphicPipeline(GraphicPipeline&&) = delete;
  GraphicPipeline& operator=(GraphicPipeline&&) = delete;

public:
  struct InitInfo
  {
    std::vector<vk::VertexInputBindingDescription> vertexDescriptions;
    std::vector<vk::VertexInputAttributeDescription> attributeDescriptions;
    std::vector<vk::PipelineShaderStageCreateInfo> stages;


    vk::Extent2D extent = {0, 0};

    vk::PolygonMode polygonMode = vk::PolygonMode::eFill;

    std::vector<vk::Format> colorFormats;
    std::vector<vk::PipelineColorBlendAttachmentState> colorBlendings;


    vk::Format depthFormat = vk::Format::eUndefined;
    vk::PipelineDepthStencilStateCreateInfo depthStensil = {};

    std::vector<vk::PushConstantRange> pushConstantRanges = {};

    std::vector<vk::DescriptorSetLayout> descriptorSetLayouts = {};

    vk::Device device{};
  };
  void Init(const InitInfo& info);

public:
  vk::Pipeline GetVkPipeline() { return m_pipeline.get(); }
  vk::PipelineLayout GetVkPipelineLayout() { return m_pipelineLayout.get(); }

private:
  vk::UniquePipelineLayout m_pipelineLayout;
  vk::UniquePipeline m_pipeline;
};
} // namespace tide::render_system::vulkan
