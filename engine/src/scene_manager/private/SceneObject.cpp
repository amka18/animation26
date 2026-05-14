#include <SceneObject.hpp>

namespace tide::scene_manager
{

SceneObject::SceneObject(
  const std::string& name,
  std::uint32_t rootNodeID,
  std::vector<Node> nodes,
  std::vector<Bone> bones,
  glm::vec3 position,
  glm::vec3 rotation,
  glm::vec3 scale)
  : m_name(name)
  , m_rootNodeID(rootNodeID)
  , m_nodes(std::move(nodes))
  , m_bones(std::move(bones))
  , m_position(position)
  , m_scale(scale)
{
  SetRotation(rotation);
  m_dirty = true;

  m_nodeNameToIDMap.reserve(m_nodes.size());

  for (std::uint32_t nodeID = 0; nodeID < m_nodes.size(); nodeID++)
  {
    m_nodeNameToIDMap[m_nodes[nodeID].name] = nodeID;
  }
}

std::uint32_t SceneObject::GetNodeID(const std::string& nodeName)
{
  auto it = m_nodeNameToIDMap.find(nodeName);

  return it != m_nodeNameToIDMap.end() ? it->second : UINT32_MAX;
}

void SceneObject::SetPosition(glm::vec3 newPosition)
{
  m_position = newPosition;
  m_dirty = true;
}

void SceneObject::SetRotation(glm::vec3 newRotation)
{
  glm::vec3 eulerRadians = glm::radians(newRotation);
  glm::quat rotation = glm::quat(eulerRadians);
  m_rotation = rotation;

  m_dirty = true;
}
void SceneObject::SetScale(glm::vec3 newScale)
{
  m_scale = newScale;

  m_dirty = true;
}

void SceneObject::SetTransform(glm::vec3 newPosition, glm::vec3 newRotation, glm::vec3 newScale)
{
  m_position = newPosition;

  glm::vec3 eulerRadians = glm::radians(newRotation);
  glm::quat rotation = glm::quat(eulerRadians);
  m_rotation = rotation;

  m_scale = newScale;

  m_dirty = true;
}

void SceneObject::SetNodeLocalTransform(
  std::uint32_t nodeID, glm::vec3 newPosition, glm::quat newRotation, glm::vec3 newScale)
{
  assert(nodeID < m_nodes.size());

  m_nodes[nodeID].localTransform = glm::translate(glm::mat4(1.0f), newPosition) *
    glm::mat4_cast(newRotation) * glm::scale(glm::mat4(1.0f), newScale);

  m_dirty = true;
}

void SceneObject::SetNodeLocalTransform(std::uint32_t nodeID, glm::mat4 newTransform)
{
  assert(nodeID < m_nodes.size());

  m_nodes[nodeID].localTransform = newTransform;

  m_dirty = true;
}

void SceneObject::Update()
{
  if (m_dirty)
  {
    UpdateGlobalTransforms();
  }
}

void SceneObject::UpdateGlobalTransforms()
{
  assert(m_rootNodeID < UINT32_MAX);

  m_transform = glm::translate(glm::mat4(1.0f), m_position) * glm::mat4_cast(m_rotation) *
    glm::scale(glm::mat4(1.0f), m_scale);

  UpdateBranch(m_rootNodeID, m_transform);

  m_dirty = false;
}

void SceneObject::UpdateBranch(std::uint32_t nodeID, const glm::mat4& parentGlobalTransform)
{
  Node& node = m_nodes[nodeID];

  node.globalTransform = parentGlobalTransform * node.localTransform;

  // mesh
  for (const auto& attachmentMesh : node.attachmentMeshes)
  {
    if (attachmentMesh.isStatic)
    {
      render_system::g_renderSystem->SetTransform(attachmentMesh.transformID,
      node.globalTransform);
    }

  }

  // bone
  if (node.boneID != UINT32_MAX)
  {
    assert(node.boneID < m_bones.size());

    Bone& bone = m_bones[node.boneID];

    render_system::g_renderSystem->SetBoneMatrix(
      bone.boneMatrixID, node.globalTransform * bone.offsetMatrix);
  }

  for (std::uint32_t childID : node.childrenIDs)
  {
    UpdateBranch(childID, node.globalTransform);
  }
}


} // namespace tide::scene_manager
