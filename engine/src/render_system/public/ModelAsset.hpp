#pragma once
#include <render_system/export.hpp>

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>


namespace tide::render_system
{

struct RENDER_SYSTEM_API ModelAsset final
{
  std::string name;
  std::string path;

  std::uint32_t rootNodeDescID{};

  struct NodeDesc
  {
    std::string name;
    std::uint32_t nodeID{};
    std::uint32_t parentID = UINT32_MAX;
    std::vector<std::uint32_t> children;

    std::vector<std::uint32_t> meshAttachmentDescIDs;

    std::uint32_t boneDescID = UINT32_MAX;

    glm::vec3 localPosition = glm::vec3(0.0f);
    glm::quat localRotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
    glm::vec3 localScale = glm::vec3(1.0f);
  };
  std::vector<NodeDesc> nodeDescs;

  struct MeshDesc
  {
    std::uint32_t indexCount{};
    std::uint32_t firstIndex{};
    std::uint32_t firstVertex{};
    std::uint32_t materialDescID{};
  };
  std::vector<MeshDesc> meshDescs;

  struct MeshAttachmentDesc
  {
    std::uint32_t meshDescID{};
    bool isStatic{};
  };
  std::vector<MeshAttachmentDesc> meshAttachmentDescs;

  struct BoneDesc
  {
    std::string name;
    std::uint32_t boneID;
    std::uint32_t nodeDescID = UINT32_MAX;
    glm::mat4 offsetMatrix;
  };
  std::vector<BoneDesc> boneDescs;

  struct SkeletonDesc
  {
    std::string ozzSkeletalPath;
    std::vector<std::uint32_t> nodeIDs;
  } skeletonDesc;

  struct MaterialDesc
  {
    std::string name;

    struct TextureDesc
    {
      glm::uvec2 size{};
      std::vector<std::byte> imageData;
    } textureDesc;

    glm::u8vec4 color = glm::u8vec4(255);
  };
  std::vector<MaterialDesc> materialDescs;

  struct AnimationsDesc
  {
    std::string ozzAnimationPath;
    std::uint32_t ozzAnimationCount{};
  } animationsDesc;

  struct BufferDesc
  {
    std::uint32_t offsetBytes;
    std::uint32_t sizeBytes;
  };
  BufferDesc vertexDescription;
  BufferDesc indexDescription;

  std::vector<std::byte> buffer;
};

} // namespace tide::render_system
