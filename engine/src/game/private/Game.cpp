#include <InputHandler.hpp>
#include "Window.hpp"
#include <Game.hpp>
#include <PlatformSystem.hpp>
#include <RenderSystem.hpp>
#include <Camera.hpp>
#include <Timer.hpp>

namespace tide::game
{

Game::Game() {}

void Game::Init()
{
  core::g_mainCamera = new core::Camera(
    core::Camera::CreateInfo{
      .zoom = 1.0,
      .viewSize = 5.0,
      .resolution = core::g_mainWindow->GetResolution(),
      .position = {0.0, 0.0, -5.0}});

  // level_system::g_levelSystem->LoadLevel();
}

void Game::Run()
{
  Init();

  m_timer.Reset();

  while (!core::g_mainWindow->CheckClose())
  {
    core::g_inputHandler->PollEvents();

    float dt = m_timer.GetTime();
    m_timer.Reset();
    Update(dt);

    if (core::g_mainWindow->CheckFramebufferResize())
    {
      render_system::g_renderSystem->SetResolution(core::g_mainWindow->GetResolution());
    }

    // render_system::g_RenderSystem->Render(nullptr);
  }
}

void Game::Update(float dt)
{
  float speed = 4.0f;
  float moveForward = core::g_inputHandler->GetKeyValue(core::Key::KEY_W) -
    core::g_inputHandler->GetKeyValue(core::Key::KEY_S);
  float moveSide = core::g_inputHandler->GetKeyValue(core::Key::KEY_A) -
    core::g_inputHandler->GetKeyValue(core::Key::KEY_D);
  glm::vec3 offset = glm::vec3(moveSide, moveForward, 0.0);
  offset *= speed * dt;
  core::g_mainCamera->Move(offset);
}

} // namespace tide::game
