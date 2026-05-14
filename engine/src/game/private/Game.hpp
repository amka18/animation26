#pragma once
#include <Timer.hpp>
#include <spdlog/spdlog.h>


namespace tide::game
{
class Game final
{
public:
  Game();

  Game(const Game&) = delete;
  Game& operator=(const Game&) = delete;

  Game(Game&&) = delete;
  Game& operator=(Game&&) = delete;

public:
  void Run();

private:
  void Init();
  void Update(float dt);

private:
  core::Timer m_timer;
};

} // namespace tide::game
