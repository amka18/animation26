#pragma once
#include "core/export.hpp"

#include <vulkan/vulkan.hpp>
#define VK_USE_PLATFORM_WIN32_KHR
#include <GLFW/glfw3.h>
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>

#include <glm/glm.hpp>

namespace tide::core
{
class CORE_API Window final
{
public:
  struct CreateInfo
  {
    std::string name;
    std::uint32_t width;
    std::uint32_t height;
  };
  Window(const CreateInfo& info);

  Window() = delete;

  Window(const Window&) = delete;
  Window& operator=(const Window&) = delete;

  Window(Window&&) = delete;
  Window& operator=(Window&&) = delete;

  ~Window();

public:
  glm::uvec2 GetResolution() { return m_resolution; }
  GLFWwindow* GetGLFWWindow() const { return m_window; }
  vk::SurfaceKHR GetVulkanSurface(vk::Instance instance);

  bool CheckClose();
  bool CheckFramebufferResize();

  void WindowResize(glm::uvec2 resolution);
  void WindowClose();

  void Destroy();

private:
  bool m_framebufferResize = false;

private:
  glm::uvec2 m_resolution;
  std::string m_name;
  GLFWwindow* m_window = nullptr;
};

extern CORE_API Window* g_mainWindow;
} // namespace tide::core
