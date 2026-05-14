#pragma once
#include <scene_manager/export.hpp>

#include <RenderSystem.hpp>

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <unordered_map>


namespace tide::scene_manager
{

struct Node
{
  std::string name;
  std::uint32_t nodeID{};
  std::uint32_t parentID{};
  std::vector<std::uint32_t> childrenIDs;

  glm::mat4 localTransform = glm::mat4(1.0);
  glm::mat4 globalTransform = glm::mat4(1.0);

  std::uint32_t boneID = UINT32_MAX;

  struct AttachmentMesh
  {
    bool isStatic{};
    std::uint32_t instanceID;
    std::uint32_t transformID;
  };
  std::vector<AttachmentMesh> attachmentMeshes;
};

struct Bone
{
  std::string name;
  std::uint32_t boneID{};
  std::uint32_t nodeID{};

  glm::mat4 offsetMatrix = glm::mat4(1.0f);

  std::uint32_t boneMatrixID{};
};

class SCENE_MANAGER_API SceneObject
{
public:
  struct CreateInfo
  {
  };
  SceneObject(
    const std::string& name,
    std::uint32_t rootNodeID,
    std::vector<Node> nodes,
    std::vector<Bone> bones,
    glm::vec3 position,
    glm::vec3 rotation,
    glm::vec3 scale);

  SceneObject(const SceneObject&) = delete;
  SceneObject& operator=(const SceneObject&) = delete;

  SceneObject(SceneObject&&) noexcept = default;
  SceneObject& operator=(SceneObject&&) noexcept = default;

public:
  const std::string& GetName() const { return m_name; }
  const glm::vec3& GetPosition() const { return m_position; }
  const glm::quat& GetRotation() const { return m_rotation; }
  const glm::vec3& GetScale() const { return m_scale; }

  std::uint32_t GetNodeID(const std::string& nodeName);

public:
  void SetPosition(glm::vec3 newPosition);
  void SetRotation(glm::vec3 newRotation);
  void SetScale(glm::vec3 newScale);
  void SetTransform(glm::vec3 newPosition, glm::vec3 newRotation, glm::vec3 newScale);

  void SetNodeLocalTransform(
    std::uint32_t nodeID, glm::vec3 newPosition, glm::quat newRotation, glm::vec3 newScale);
  void SetNodeLocalTransform(std::uint32_t nodeID, glm::mat4 newTransform);

public:
  void Update();

private:
  void UpdateGlobalTransforms();
  void UpdateBranch(std::uint32_t nodeID, const glm::mat4& parentGlobalTransform);

private:
  std::string m_name;

  std::uint32_t m_rootNodeID{};
  std::vector<Node> m_nodes;
  std::unordered_map<std::string, std::uint32_t> m_nodeNameToIDMap;

  std::vector<Bone> m_bones;

  bool m_dirty = true;

  glm::vec3 m_position = glm::vec3(0.0f);
  glm::quat m_rotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
  glm::vec3 m_scale = glm::vec3(1.0f);

  glm::mat4 m_transform = glm::mat4(1.0f);
};
} // namespace tide::scene_manager
