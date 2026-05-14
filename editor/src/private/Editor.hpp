#pragma once
#include <SceneManager.hpp>
#include <Timer.hpp>
#include <ImGuiModule.hpp>
#include <LevelEditor.hpp>
#include <ModelBaker.hpp>

#include <memory>
#include <spdlog/spdlog.h>


namespace tide::editor
{
class Editor final
{
public:
  Editor();

  Editor(const Editor&) = delete;
  Editor& operator=(const Editor&) = delete;

  Editor(Editor&&) = delete;
  Editor& operator=(Editor&&) = delete;

public:
  void Run();

private:
  void Init();
  void DrawImGui();
  void Update(float dt);
  void Shutdown();

private:
  struct DEBUG_INFO
  {
    float fps = 0.0f;
    std::uint32_t frameCount = 0;
    float period = 1.0f;
    float time = 0.0f;
  } m_debugInfo;

private:
  core::Timer m_timer;
  std::unique_ptr<tide::imgui_module::ImGuiModule> m_uiEditor;
  std::unique_ptr<LevelEditor> m_levelEditor;
  std::unique_ptr<ModelBaker> m_modelBaker;
};

} // namespace tide::editor
