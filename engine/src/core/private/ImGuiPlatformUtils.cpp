#include <ImGuiPlatformUtils.hpp>

namespace tide::core::imgui_utils
{

void SetImGuiInput(GLFWwindow* glfwWindow, ImGuiContext* imGuiContext)
{
  ImGui::SetCurrentContext(imGuiContext);
  ImGui_ImplGlfw_InitForVulkan(glfwWindow, true);
}

void UpdateImGuiInput()
{
  ImGui_ImplGlfw_NewFrame();
}

void ShutdownInputSystem()
{
  ImGui_ImplGlfw_Shutdown();
}
} // namespace tide::core::imgui_utils
