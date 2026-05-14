#include "AnimationSystem.hpp"
#include "LevelEditor.hpp"
#include "ModelAsset.hpp"
#include "ModelBaker.hpp"
#include "PlatformSystem.hpp"
#include "SceneManager.hpp"
#include <Editor.hpp>
#include <InputHandler.hpp>
#include <Camera.hpp>
#include <Window.hpp>
#include <RenderSystem.hpp>
#include <ImGuiPlatformUtils.hpp>
#include <FileManager.hpp>
#include <memory>

namespace tide::editor
{

Editor::Editor()
  : m_uiEditor(std::make_unique<tide::imgui_module::ImGuiModule>())
  , m_levelEditor(std::make_unique<LevelEditor>())
  , m_modelBaker(std::make_unique<ModelBaker>())
{
}

void Editor::Init()
{
  tide::core::imgui_utils::SetImGuiInput(
    core::g_mainWindow->GetGLFWWindow(), m_uiEditor->GetImGuiContext());

  m_uiEditor->InitRender(tide::render_system::g_renderSystem->GetVulkanContext());
  ImGui::SetCurrentContext(m_uiEditor->GetImGuiContext());

  tide::render_system::g_renderSystem->SetImGuiContext(m_uiEditor->GetImGuiContext());

  core::g_mainCamera = new core::Camera(
    core::Camera::CreateInfo{
      .zoom = 1.0,
      .viewSize = 5.0,
      .resolution = core::g_mainWindow->GetResolution(),
      .fov = 45,
      .nearPlane = 0.1f,
      .farPlane = 1000.0f,
      .position = glm::vec3(0.0, 0.0, -5.0),
      .rotation = glm::vec3(0.0f)});


  std::unique_ptr<render_system::ModelAsset> modelAsset =
    m_modelBaker->BakedModel(core::g_fileManager->GetEngineModelDir() / "MOB1_Walk_F_Loop.fbx");


  std::uint32_t modelID = scene_manager::g_sceneManager->AddSceneObject(
    *modelAsset, glm::vec3(0.0, 0.0, 0.0), glm::vec3(180.0f, 180.0f, 0.0f), glm::vec3(0.01f));

  std::uint32_t modelSkeletonID = animation_sytem::g_animationSystem->LoadSkeleton(
    modelAsset->skeletonDesc.ozzSkeletalPath, "base");

  std::string p =
    core::g_fileManager->GetEngineModelDir().string() + "/animation_MOB1_Jog_L_Jump_RU.ozz";

  std::uint32_t modelAnimationWalkID = animation_sytem::g_animationSystem->LoadAnimation(
    modelAsset->animationsDesc.ozzAnimationPath, modelSkeletonID, "base");

  std::uint32_t modelInstance = animation_sytem::g_animationSystem->CreateAnimationInstance(
    modelID, modelSkeletonID, modelAnimationWalkID);
}

void Editor::Run()
{
  assert(core::g_fileManager);

  assert(core::g_platformSystem);
  assert(core::g_mainWindow);
  assert(core::g_inputHandler);

  assert(render_system::g_renderSystem);

  Init();

  assert(core::g_mainCamera);
  assert(m_uiEditor);
  assert(m_levelEditor);

  m_timer.Reset();

  while (!core::g_mainWindow->CheckClose())
  {
    core::g_inputHandler->Update();
    core::g_inputHandler->PollEvents();

    float dt = m_timer.GetTime();
    m_timer.Reset();

    // debug info
    {
      m_debugInfo.time += dt;
      m_debugInfo.frameCount++;

      if (m_debugInfo.time > 1.0f)
      {
        m_debugInfo.fps = m_debugInfo.frameCount / m_debugInfo.time;
        m_debugInfo.frameCount = 0;
        m_debugInfo.time = 0;
      }
    }

    Update(dt);
    tide::core::imgui_utils::UpdateImGuiInput();

    if (core::g_mainWindow->CheckFramebufferResize())
    {
      render_system::g_renderSystem->SetResolution(core::g_mainWindow->GetResolution());
    }

    DrawImGui();
    render_system::g_renderSystem->Render(ImGui::GetDrawData());
  }

  Shutdown();
}

void Editor::Update(float dt)
{
  if (core::g_inputHandler->IsKeyPressed(core::Key::KEY_ESCAPE))
  {
    core::g_mainWindow->WindowClose();
  }

  m_levelEditor->Update(dt);

  animation_sytem::g_animationSystem->Update(dt);
  scene_manager::g_sceneManager->Update();
}

void Editor::DrawImGui()
{
  ImGui::NewFrame();

  ImGui::Begin("debug info");
  ImGui::Text("FPS: %.1f", m_debugInfo.fps);
  ImGui::End();

  m_levelEditor->DrawImGui();
  ImGui::Render();
}

void Editor::Shutdown()
{
  m_levelEditor.reset();

  if (m_uiEditor)
  {
    m_uiEditor->CleanupRender();
    tide::core::imgui_utils::ShutdownInputSystem();
    m_uiEditor.reset();
  }
}

} // namespace tide::editor
