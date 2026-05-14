#include <Timer.hpp>

namespace tide::core
{

Timer::Timer()
{
  Reset();
}

void Timer::Reset()
{
  m_timePoint = std::chrono::steady_clock::now();
}

float Timer::GetTime()
{
  std::chrono::steady_clock::time_point nowTime = std::chrono::steady_clock::now();
  return std::chrono::duration<float>(nowTime - m_timePoint).count();
}

} // namespace tide::core
