#pragma once
#include <render_core/export.hpp>

#include <VulkanContext.hpp>
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_vulkan.h>

namespace tide::render_system::imgui_utils
{
void VULKAN_CONTEXT_API SetImGuiRender(
  tide::render_system::vulkan::VulkanContext& vulkanContext, ImGuiContext* imGuiContext);
}
