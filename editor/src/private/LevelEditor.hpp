#pragma once
#include <RenderSystem.hpp>
#include <ImGuiModule.hpp>

#include <spdlog/spdlog.h>

namespace tide::editor
{
class LevelEditor final
{
public:
  LevelEditor() = default;

  LevelEditor(const LevelEditor&) = delete;
  LevelEditor& operator=(const LevelEditor&) = delete;

  LevelEditor(LevelEditor&&) = delete;
  LevelEditor& operator=(LevelEditor&&) = delete;

public:
  void Update(float dt);
  void DrawImGui();

private:
  bool m_cursorDisabledMode = false;
};

} // namespace tide::editor
