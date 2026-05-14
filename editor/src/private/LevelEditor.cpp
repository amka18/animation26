#include "GLFW/glfw3.h"
#include <LevelEditor.hpp>
#include <InputHandler.hpp>
#include <Camera.hpp>
#include <winuser.h>

namespace tide::editor
{

void LevelEditor::Update(float dt)
{
  if (core::g_inputHandler->IsMouseButtonJustPressed(core::Mouse::RIGHT_BUTTON))
  {
    m_cursorDisabledMode = true;
    core::g_platformSystem->SetInputMode(GLFW_CURSOR, GLFW_CURSOR_DISABLED);
  }

  if (core::g_inputHandler->IsMouseButtonJustReleased(core::Mouse::RIGHT_BUTTON))
  {
    m_cursorDisabledMode = false;
    core::g_platformSystem->SetInputMode(GLFW_CURSOR, GLFW_CURSOR_NORMAL);
  }

  if (
    m_cursorDisabledMode && !core::g_inputHandler->IsMouseButtonPressed(core::Mouse::RIGHT_BUTTON))
  {
    m_cursorDisabledMode = false;
    core::g_platformSystem->SetInputMode(GLFW_CURSOR, GLFW_CURSOR_NORMAL);
  }

  if (m_cursorDisabledMode)
  {
    glm::vec2 mouseDelta = core::g_inputHandler->GetMouseDelta();
    float sensitivity = 0.2f;
    glm::vec2 angle = glm::vec2(-mouseDelta.y, -mouseDelta.x) * sensitivity;
    core::g_mainCamera->Rotate(angle);

    float moveFront = core::g_inputHandler->GetKeyValue(core::Key::KEY_W) -
      core::g_inputHandler->GetKeyValue(core::Key::KEY_S);
    float moveSide = core::g_inputHandler->GetKeyValue(core::Key::KEY_D) -
      core::g_inputHandler->GetKeyValue(core::Key::KEY_A);

    glm::vec3 front = core::g_mainCamera->GetFront();
    glm::vec3 right = core::g_mainCamera->GetRight();
    float speed = 10.0f;
    glm::vec3 offset = front * moveFront + right * moveSide;
    core::g_mainCamera->Move(offset * speed * dt);
  }
}

void LevelEditor::DrawImGui() {}

} // namespace tide::editor
