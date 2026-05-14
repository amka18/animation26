#include <FileManager.hpp>

namespace tide::core
{
FileManager* g_fileManager = nullptr;

FileManager::FileManager(const std::string& engineRoot, const std::string& projectRoot)
  : m_engineRoot(engineRoot)
  , m_projectRoot(projectRoot)
{
}

std::filesystem::path FileManager::GetEngineShaderDir()
{
  return m_engineRoot / "assets/shaders";
}

std::filesystem::path FileManager::GetEngineTextureDir()
{
  return m_engineRoot / "assets/textures";
}

std::filesystem::path FileManager::GetEngineModelDir()
{
  return m_engineRoot / "assets/models";
}

std::filesystem::path FileManager::GetProjectDir()
{
  return m_projectRoot;
}

} // namespace tide::core
