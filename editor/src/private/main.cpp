#include <PlatformSystem.hpp>
#include <FileManager.hpp>
#include <RenderSystem.hpp>
#include <SceneManager.hpp>
#include <AnimationSystem.hpp>
#include <Editor.hpp>


using namespace tide;

int main()
{
  core::g_platformSystem = new core::PlatformSystem();
  core::g_platformSystem->Init(
    core::PlatformSystem::InitInfo{
      .programName = "Tidelands level editor", .winWidth = 1000, .winHeight = 700});

  std::string engineRoot = "C:/game_engines/tidelands/engine";
  std::string projectRoot = "C:/game_engines/tidelands/projects/sample";
  core::g_fileManager = new core::FileManager(engineRoot, projectRoot);

  render_system::g_renderSystem = new render_system::RenderSystem(
    render_system::RenderSystem::CreateInfo{
      .resolution = core::g_mainWindow->GetResolution(), .maxFramesInFlight = 1});

  scene_manager::g_sceneManager = new scene_manager::SceneManager();

  animation_sytem::g_animationSystem = new animation_sytem::AnimationSystem();

  editor::Editor editor = tide::editor::Editor();
  editor.Run();

  delete animation_sytem::g_animationSystem;
  core::g_platformSystem->Terminate();

  return 0;
}
