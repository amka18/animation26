#pragma once
#include <core/export.hpp>

#include <spdlog/spdlog.h>

#include <filesystem>

namespace tide::core
{
class CORE_API FileManager final
{
public:
  FileManager(const std::string& engineRoot, const std::string& projectRoot);

  FileManager() = delete;

  FileManager(const FileManager&) = delete;
  FileManager& operator=(const FileManager&) = delete;

  FileManager(FileManager&&) = delete;
  FileManager& operator=(FileManager&&) = delete;

public:
  std::filesystem::path GetEngineShaderDir();
  std::filesystem::path GetEngineTextureDir();
  std::filesystem::path GetEngineModelDir();
  std::filesystem::path GetProjectDir();

private:
  std::filesystem::path m_engineRoot;
  std::filesystem::path m_projectRoot;
};

extern CORE_API FileManager* g_fileManager;
} // namespace tide::core
