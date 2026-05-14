#include "ModelAsset.hpp"
#include <SceneManager.hpp>

#include <RenderSystem.hpp>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>


namespace tide::scene_manager
{

SceneManager* g_sceneManager = nullptr;

SceneManager::SceneManager()
{
  m_sceneObjects.reserve(1000);
}

std::uint32_t SceneManager::AddSceneObject(
  const render_system::ModelAsset& modelAsset,
  glm::vec3 position,
  glm::vec3 rotation,
  glm::vec3 scale)
{

  auto [firstInstanceID, firstTransformID, firstBoneID] =
    render_system::g_renderSystem->CreateRenderObject(modelAsset);


  const std::vector<render_system::ModelAsset::NodeDesc>& nodeDescs = modelAsset.nodeDescs;
  const std::vector<render_system::ModelAsset::BoneDesc>& boneDescs = modelAsset.boneDescs;

  std::vector<Node> nodes;
  nodes.reserve(nodeDescs.size());

  // загрузка нод
  for (std::uint32_t nodeID = 0; nodeID < nodeDescs.size(); nodeID++)
  {

    Node& node = nodes.emplace_back();

    // name
    node.name = nodeDescs[nodeID].name;

    // set id
    node.nodeID = nodeID;

    // set parent
    node.parentID = nodeDescs[nodeID].parentID;

    // set children
    node.childrenIDs = nodeDescs[nodeID].children;

    // set local transform
    node.localTransform = glm::translate(glm::mat4(1.0f), nodeDescs[nodeID].localPosition) *
      glm::mat4_cast(nodeDescs[nodeID].localRotation) *
      glm::scale(glm::mat4(1.0f), nodeDescs[nodeID].localScale);

    // set bone
    node.boneID = nodeDescs[nodeID].boneDescID;

    // set instance
    for (std::uint32_t meshAttachmentInd = 0;
         meshAttachmentInd < nodeDescs[nodeID].meshAttachmentDescIDs.size();
         meshAttachmentInd++)
    {
      std::uint32_t instanceID = firstInstanceID + meshAttachmentInd;
      std::uint32_t transformID = firstTransformID + meshAttachmentInd;

      const render_system::ModelAsset::MeshAttachmentDesc& meshAttachment =
        modelAsset.meshAttachmentDescs[nodeDescs[nodeID].meshAttachmentDescIDs[meshAttachmentInd]];

      node.attachmentMeshes.push_back({meshAttachment.isStatic, instanceID, transformID});
    }
  }

  // bone
  std::vector<Bone> bones;
  bones.reserve(boneDescs.size());

  for (std::uint32_t boneID = 0; boneID < boneDescs.size(); boneID++)
  {

    Bone& bone = bones.emplace_back();

    // set name
    bone.name = boneDescs[boneID].name;

    // set id
    bone.boneID = boneID;

    // set node id
    bone.nodeID = boneDescs[boneID].nodeDescID;

    // set offset matrix
    bone.offsetMatrix = boneDescs[boneID].offsetMatrix;

    // set bone matrix id
    bone.boneMatrixID = firstBoneID + boneID;
  }


  std::uint32_t objectID = m_sceneObjects.size();

  m_sceneObjects.emplace_back(SceneObject(
    modelAsset.name,
    modelAsset.rootNodeDescID,
    std::move(nodes),
    std::move(bones),
    position,
    rotation,
    scale));

  return objectID;
}

void SceneManager::Update()
{
  for (auto& sceneObject : m_sceneObjects)
  {
    sceneObject.Update();
  }
}

} // namespace tide::scene_manager
