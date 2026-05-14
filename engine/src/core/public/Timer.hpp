#pragma once
#include "core/export.hpp"
#include <chrono>

namespace tide::core
{
class CORE_API Timer final
{
public:
  Timer();

  Timer(const Timer&) = delete;
  Timer& operator=(const Timer&) = delete;

  Timer(Timer&&) = delete;
  Timer& operator=(Timer&&) = delete;

public:
  void Reset();
  float GetTime();

private:
  std::chrono::steady_clock::time_point m_timePoint;
};
} // namespace tide::core
