#pragma once
#include <core/export.hpp>

#include <glm/glm.hpp>
#include <Window.hpp>

#include <spdlog/spdlog.h>

namespace tide::core
{

constexpr std::size_t MAX_KEY = 512;
constexpr std::size_t MAX_MOUSE_BUTTON = 8;

enum class Key : std::size_t
{
  KEY_W = GLFW_KEY_W,
  KEY_S = GLFW_KEY_S,
  KEY_D = GLFW_KEY_D,
  KEY_A = GLFW_KEY_A,
  KEY_F = GLFW_KEY_F,
  KEY_ESCAPE = GLFW_KEY_ESCAPE,
};

enum class Mouse : std::size_t
{
  LEFT_BUTTON = GLFW_MOUSE_BUTTON_LEFT,
  RIGHT_BUTTON = GLFW_MOUSE_BUTTON_RIGHT,
  SCROLL = GLFW_MOUSE_BUTTON_MIDDLE,
};

class CORE_API InputHandler final
{
public:
  InputHandler(GLFWwindow* mainWindow);

  InputHandler() = delete;

  InputHandler(const InputHandler&) = delete;
  InputHandler& operator=(const InputHandler&) = delete;

  InputHandler(InputHandler&&) = delete;
  InputHandler& operator=(InputHandler&&) = delete;

public:
  bool IsKeyPressed(Key key) const;
  bool IsKeyJustPressed(Key key) const;
  bool IsKeyJustReleased(Key key) const;
  float GetKeyValue(Key key) const;

  bool IsMouseButtonPressed(Mouse button) const;
  bool IsMouseButtonJustPressed(Mouse button) const;
  bool IsMouseButtonJustReleased(Mouse button) const;

  glm::vec2 GetMousePos() const { return m_mousePos; }
  glm::vec2 GetMouseDelta() const { return m_mouseDelta; }
  float GetScrollOffset() const { return m_scrollOffset; }

  void PollEvents();
  void Update();

private:
  static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
  static void MousePosCallback(GLFWwindow* window, double xPos, double yPos);
  static void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
  static void ScrollCallback(GLFWwindow* window, double xOffset, double yOffset);

private:
  std::array<bool, MAX_KEY> m_keyStates = {};
  std::array<bool, MAX_KEY> m_prevKeyStates = {};

  std::array<bool, MAX_MOUSE_BUTTON> m_mouseStates = {};
  std::array<bool, MAX_MOUSE_BUTTON> m_prevMouseStates = {};

  glm::vec2 m_mousePos = {};
  glm::vec2 m_prevMousePos = {};
  glm::vec2 m_mouseDelta{0.0f};

  float m_scrollOffset = 0.0f;

private:
  GLFWwindow* m_mainWindow;
};

extern CORE_API InputHandler* g_inputHandler;

} // namespace tide::core
