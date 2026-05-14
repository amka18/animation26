#pragma once
#include <core/export.hpp>
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>

namespace tide::core
{
class CORE_API PlatformSystem final
{
public:
  PlatformSystem() = default;
  ~PlatformSystem();

public:
  struct InitInfo
  {
    std::string programName;
    std::uint32_t winWidth;
    std::uint32_t winHeight;
  };
  void Init(const InitInfo& info);
  void SetInputMode(int mode, int value);
  void Terminate();

public:
  std::vector<const char*> GetVulkanInstanceExtensions();
};

extern CORE_API PlatformSystem* g_platformSystem;
} // namespace tide::core
