#pragma once
#include <imgui_module/export.hpp>

#include <Vulkan.hpp>
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_vulkan.h>
#include <glm/glm.hpp>
#include <VulkanContext.hpp>


namespace tide::imgui_module
{

class IMGUI_MODULE_API ImGuiModule final
{
public:
  ImGuiModule();

  ImGuiModule(const ImGuiModule&) = delete;
  ImGuiModule& operator=(const ImGuiModule&) = delete;

  ImGuiModule(ImGuiModule&&) = delete;
  ImGuiModule& operator=(ImGuiModule&&) = delete;

  ~ImGuiModule();

public:
  void InitRender(tide::render_system::vulkan::VulkanContext& vulkanContext);
  void CleanupRender();

public:
  ImGuiContext* GetImGuiContext() { return m_imGuiContext; }

private:
  vk::UniqueDescriptorPool m_descriptorPool{};
  vk::Device m_device{};
  vk::Instance m_instance{};
  vk::Queue m_submitQueue{};
  ImGuiContext* m_imGuiContext;
};

} // namespace tide::imgui_module
