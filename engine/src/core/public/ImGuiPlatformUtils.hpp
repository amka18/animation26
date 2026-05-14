#pragma once
#include <core/export.hpp>

#include <GLFW/glfw3.h>
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_vulkan.h>

namespace tide::core::imgui_utils
{
void CORE_API SetImGuiInput(GLFWwindow* glfwWindow, ImGuiContext* imGuiContext);
void CORE_API UpdateImGuiInput();
void CORE_API ShutdownInputSystem();
} // namespace tide::core::imgui_utils
