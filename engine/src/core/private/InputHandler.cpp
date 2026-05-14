#include <InputHandler.hpp>

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

namespace tide::core
{
InputHandler* g_inputHandler = nullptr;

InputHandler::InputHandler(GLFWwindow* mainWindow)
  : m_mainWindow(mainWindow)
{
  assert(m_mainWindow);

  glfwSetWindowUserPointer(mainWindow, this);

  glfwSetKeyCallback(mainWindow, KeyCallback);
  glfwSetCursorPosCallback(mainWindow, MousePosCallback);
  glfwSetMouseButtonCallback(mainWindow, MouseButtonCallback);
  glfwSetScrollCallback(mainWindow, ScrollCallback);

  {
    double mousePosX, mousePosY;
    glfwGetCursorPos(mainWindow, &mousePosX, &mousePosY);
    m_mousePos = glm::vec2(static_cast<float>(mousePosX), static_cast<float>(mousePosY));
    m_prevMousePos = m_mousePos;
  }

  m_keyStates.fill(false);
  m_prevKeyStates.fill(false);

  m_mouseStates.fill(false);
  m_prevMouseStates.fill(false);
}

bool InputHandler::IsKeyPressed(Key key) const
{
  std::size_t keyID = static_cast<std::size_t>(key);
  assert(keyID < MAX_KEY);
  return m_keyStates[keyID];
}

bool InputHandler::IsKeyJustPressed(Key key) const
{
  std::size_t keyID = static_cast<std::size_t>(key);
  assert(keyID < MAX_KEY);
  return m_keyStates[keyID] && !m_prevKeyStates[keyID];
}

bool InputHandler::IsKeyJustReleased(Key key) const
{
  std::size_t keyID = static_cast<std::size_t>(key);
  assert(keyID < MAX_KEY);
  return !m_keyStates[keyID] && m_prevKeyStates[keyID];
}

float InputHandler::GetKeyValue(Key key) const
{
  std::size_t keyID = static_cast<std::size_t>(key);
  assert(keyID < MAX_KEY);
  return m_keyStates[keyID] ? 1.0f : 0.0f;
}

bool InputHandler::IsMouseButtonPressed(Mouse button) const
{
  const auto buttonID = static_cast<std::size_t>(button);
  assert(buttonID < MAX_MOUSE_BUTTON);
  return m_mouseStates[buttonID];
}

bool InputHandler::IsMouseButtonJustPressed(Mouse button) const
{
  const auto buttonID = static_cast<std::size_t>(button);
  assert(buttonID < MAX_MOUSE_BUTTON);
  return m_mouseStates[buttonID] && !m_prevMouseStates[buttonID];
}

bool InputHandler::IsMouseButtonJustReleased(Mouse button) const
{
  const auto buttonID = static_cast<std::size_t>(button);
  assert(buttonID < MAX_MOUSE_BUTTON);
  return !m_mouseStates[buttonID] && m_prevMouseStates[buttonID];
}

void InputHandler::PollEvents()
{
  glfwPollEvents();
}

void InputHandler::Update()
{
  m_prevKeyStates = m_keyStates;
  m_prevMouseStates = m_mouseStates;

  m_mouseDelta = m_mousePos - m_prevMousePos;
  m_prevMousePos = m_mousePos;
}

void InputHandler::KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
  assert(window);

  InputHandler* handler = static_cast<InputHandler*>(glfwGetWindowUserPointer(window));
  assert(handler);

  if (key >= 0 && key < MAX_KEY)
  {
    switch (action)
    {
    case GLFW_PRESS:
    case GLFW_REPEAT:
      handler->m_keyStates[key] = true;
      break;
    case GLFW_RELEASE:
      handler->m_keyStates[key] = false;
      break;
    }
  }
}

void InputHandler::MousePosCallback(GLFWwindow* window, double xPos, double yPos)
{
  assert(window);

  InputHandler* handler = static_cast<InputHandler*>(glfwGetWindowUserPointer(window));
  assert(handler);

  handler->m_mousePos = glm::vec2(static_cast<float>(xPos), static_cast<float>(yPos));
}

void InputHandler::MouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
{
  assert(window);

  InputHandler* handler = static_cast<InputHandler*>(glfwGetWindowUserPointer(window));
  assert(handler);

  if (button >= 0 && button < MAX_MOUSE_BUTTON)
  {
    handler->m_mouseStates[button] = (action == GLFW_PRESS);
  }
}

void InputHandler::ScrollCallback(GLFWwindow* window, double xOffset, double yOffset)
{
  assert(window);

  InputHandler* handler = static_cast<InputHandler*>(glfwGetWindowUserPointer(window));
  assert(handler);

  handler->m_scrollOffset += static_cast<float>(yOffset);
}

} // namespace tide::core
