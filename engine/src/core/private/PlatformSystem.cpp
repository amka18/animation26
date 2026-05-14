#include <PlatformSystem.hpp>

#define VK_USE_PLATFORM_WIN32_KHR
#include <GLFW/glfw3.h>
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>

#include <spdlog/spdlog.h>

#include <Window.hpp>
#include <InputHandler.hpp>


namespace tide::core
{

PlatformSystem* g_platformSystem = nullptr;

void PlatformSystem::Init(const InitInfo& info)
{
  glfwInit();
  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

  g_mainWindow = new Window(
    Window::CreateInfo{.name = info.programName, .width = info.winWidth, .height = info.winHeight});
  g_inputHandler = new InputHandler(g_mainWindow->GetGLFWWindow());
}

void PlatformSystem::Terminate()
{
  if (!g_mainWindow)
  {
    g_mainWindow->Destroy();
  }

  glfwTerminate();
}

void PlatformSystem::SetInputMode(int mode, int value)
{
  assert(g_mainWindow);
  glfwSetInputMode(g_mainWindow->GetGLFWWindow(), mode, value);
}

std::vector<const char*> PlatformSystem::GetVulkanInstanceExtensions()
{
  uint32_t glfwExtCount = 0;
  const char** glfwExts = glfwGetRequiredInstanceExtensions(&glfwExtCount);
  std::vector<const char*> instanceExts(glfwExts, glfwExts + glfwExtCount);
  return instanceExts;
}

} // namespace tide::core
