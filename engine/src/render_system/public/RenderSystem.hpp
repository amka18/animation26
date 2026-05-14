#pragma once
#include <render_system/export.hpp>

#include <VulkanContext.hpp>
#include <FileManager.hpp>
#include <PlatformSystem.hpp>
#include <Window.hpp>


#include <PerFrameFences.hpp>
#include <PerFrameCommandBuffers.hpp>
#include <Buffer.hpp>
#include <GraphicPipeline.hpp>
#include <SwapChain.hpp>
#include <DescriptorSetLayoutManager.hpp>
#include <DescriptorSets.hpp>
#include <GpuUploader.hpp>

#include <Vertex.hpp>
#include <GpuBufferManager.hpp>
#include <ModelAsset.hpp>

#include <imgui.h>
#include <backends/imgui_impl_vulkan.h>

#include <Buffer.hpp>

#include <memory>

namespace tide::render_system
{

constexpr std::size_t MAX_BINDLESS_TEXTURE = 1000;


class RENDER_SYSTEM_API RenderSystem final
{
public:
  struct CreateInfo
  {
    glm::uvec2 resolution;
    std::uint32_t maxFramesInFlight = 1;
  };
  RenderSystem(const CreateInfo& info);

  RenderSystem() = delete;

  RenderSystem(const RenderSystem&) = delete;
  RenderSystem& operator=(const RenderSystem&) = delete;

  RenderSystem(RenderSystem&&) = delete;
  RenderSystem& operator=(RenderSystem&&) = delete;

public:
  vulkan::VulkanContext& GetVulkanContext() const { return *m_vulkanContext.get(); }

public:
  void SetResolution(glm::uvec2 resolution);
  void SetTransform(std::uint32_t transformID, const glm::mat4& newTransform);
  void SetBoneMatrix(std::uint32_t boneMatrixID, const glm::mat4& newBoneMatrix);

public:
  void Render(ImDrawData* imGuiDrawData);
  void SetImGuiContext(ImGuiContext* imGuiContext);

public:
  struct RenderObjectInfo
  {
    std::uint32_t firstInstanceID{};
    std::uint32_t firstTransformID{};
    std::uint32_t firstBoneID{};
  };
  RenderObjectInfo CreateRenderObject(const ModelAsset& modelAsset);

private:
  std::uint32_t CreateSampler();
  std::uint32_t CreateMaterial(glm::u8vec4 color);
  std::uint32_t CreateMaterial(
    std::uint32_t width, std::uint32_t height, std::span<const std::byte> imageData);

  void InitPipelines();
  void InitBuffers();

  void ImGuiRender(
    ImDrawData* imGuiDrawData,
    vk::ImageView view,
    glm::uvec2 resolution,
    vk::CommandBuffer commandBuffer);
  void RecreateSwapChain();

private:
  struct Mesh
  {
    std::uint32_t indexCount;
    std::uint32_t firstIndex;
    std::uint32_t firstVertex;
  };
  std::vector<Mesh> m_meshes;

  struct Instance
  {
    std::uint32_t meshID;
    std::uint32_t transformID;
    std::uint32_t materialID;
    std::uint32_t boneMatOffset;
  };
  std::vector<Instance> m_instances;

  std::vector<glm::mat4> m_transforms;
  render_core::Buffer m_transformsBuf;

  std::vector<vulkan::Sampler> m_samplers;

  std::vector<vulkan::Image> m_images;

  struct Material
  {
    std::uint32_t imageID{};
  };
  std::vector<Material> m_materials;
  render_core::Buffer m_materialsBuf;

  std::vector<glm::mat4> m_boneMatrices;
  render_core::Buffer m_boneMatricesBuf;

private:
  struct CacheData
  {
    std::uint32_t firstMeshID{};
    std::uint32_t meshCount{};

    std::vector<std::uint32_t> defaultMaterialIDs;
  };
  std::vector<CacheData> m_caches;

private:
  struct MainPushConstant
  {
    glm::mat4 projView;
    Instance instanceData;
  } m_mainPushConstant;

  struct EditorPushConstant
  {
    glm::mat4 world;
    glm::mat4 projView;
  } m_editorPushConstant;

private:
  std::uint32_t m_maxFramesInFlight = 1;
  std::uint32_t m_frameIndex{};

  bool m_recreateSwapChainFlag{};
  glm::uvec2 m_resolution{};
  std::unique_ptr<vulkan::SwapChain> m_swapChain;

  std::unique_ptr<vulkan::Image> m_depthImage;

  std::unique_ptr<vulkan::GraphicPipeline> m_mainPipeline;
  std::unique_ptr<vulkan::GraphicPipeline> m_editorPipeline;

  std::unique_ptr<vulkan::PerFrameCommandBuffers> m_perFrameCommandBuffers;

  std::unique_ptr<vulkan::PerFrameFences> m_perFrameFences;

  vulkan::DescriptorSets m_descriptorSets;

  std::unique_ptr<render_core::GpuUploader> m_gpuLoader;
  std::unique_ptr<GpuBufferManager> m_gpuBufferManager;

  std::unique_ptr<vulkan::VulkanContext> m_vulkanContext;
};

extern RENDER_SYSTEM_API RenderSystem* g_renderSystem;
} // namespace tide::render_system
