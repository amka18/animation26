#pragma once
#include <scene_manager/export.hpp>

#include <SceneObject.hpp>
#include <ModelAsset.hpp>
#include <RenderSystem.hpp>

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

#include <spdlog/spdlog.h>


namespace tide::scene_manager
{

class SCENE_MANAGER_API SceneManager final
{
public:
  SceneManager();

  SceneManager(const SceneManager&) = delete;
  SceneManager(SceneManager&&) = delete;

  SceneManager& operator=(const SceneManager&) = delete;
  SceneManager& operator=(SceneManager&&) = delete;

public:
  SceneObject* GetSceneObject(std::uint32_t sceneObjectID)
  {
    return &m_sceneObjects[sceneObjectID];
  }

public:
  std::uint32_t AddSceneObject(
    const render_system::ModelAsset& modelAsset,
    glm::vec3 position,
    glm::vec3 rotation,
    glm::vec3 scale);

  void Update();

private:
  std::vector<SceneObject> m_sceneObjects;
};

extern SCENE_MANAGER_API SceneManager* g_sceneManager;

} // namespace tide::scene_manager
