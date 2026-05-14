// #include "main.hpp"
#define VK_USE_PLATFORM_WIN32_KHR
#include <GLFW/glfw3.h>
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>

#include <Game.hpp>
#include <Window.hpp>
#include <PlatformSystem.hpp>
#include <RenderSystem.hpp>
#include <FileManager.hpp>
#include <glm/glm.hpp>
#include <Camera.hpp>

using namespace tide;


int main()
{
  // TO DO read configs

  core::g_platformSystem = new core::PlatformSystem();
  core::g_platformSystem->Init(
    core::PlatformSystem::InitInfo{.programName = "tidelands", .winWidth = 1000, .winHeight = 600});

  std::string engineRoot = "C:/game_engines/tidelands/engine";
  std::string projectRoot = "C:/game_engines/tidelands/projects/sample";
  core::g_fileManager = new core::FileManager(engineRoot, projectRoot);

  render_system::g_renderSystem = new render_system::RenderSystem(
    render_system::RenderSystem::CreateInfo{
      .resolution = core::g_mainWindow->GetResolution(), .maxFramesInFlight = 2});


  game::Game game = game::Game();
  game.Run();

  core::g_platformSystem->Terminate();

  return 0;
}
