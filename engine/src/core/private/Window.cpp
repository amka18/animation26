#include <Window.hpp>
#include <Camera.hpp>

namespace tide::core
{
Window* g_mainWindow = nullptr;

void FramebufferResizeCallback(GLFWwindow* window, int width, int height)
{
  if (g_mainWindow)
  {
    g_mainWindow->WindowResize(
      {static_cast<std::uint32_t>(width), static_cast<std::uint32_t>(height)});
  }

  if (g_mainCamera)
  {
    g_mainCamera->SetResolution({width, height});
  }
}

Window::Window(const CreateInfo& info)
  : m_resolution({info.width, info.height})
  , m_name(info.name)
{
  m_window = glfwCreateWindow(m_resolution.x, m_resolution.y, m_name.c_str(), NULL, NULL);

  glfwSetFramebufferSizeCallback(m_window, FramebufferResizeCallback);
}

Window::~Window()
{
  Destroy();
}

void Window::Destroy()
{
  if (m_window != nullptr)
  {
    glfwDestroyWindow(m_window);
  }
}

vk::SurfaceKHR Window::GetVulkanSurface(vk::Instance instance)
{
  VkSurfaceKHR surface;

  auto res = glfwCreateWindowSurface(instance, m_window, nullptr, &surface);
  assert(res == VK_SUCCESS);

  return surface;
}

bool Window::CheckFramebufferResize()
{
  // TO DO optimize
  if (m_framebufferResize)
  {
    m_framebufferResize = false;
    return true;
  }
  return false;
}

void Window::WindowResize(glm::uvec2 resolution)
{
  m_resolution = resolution;
  m_framebufferResize = true;
}

bool Window::CheckClose()
{
  return glfwWindowShouldClose(m_window);
}

void Window::WindowClose()
{
  glfwSetWindowShouldClose(m_window, GLFW_TRUE);
}

} // namespace tide::core
