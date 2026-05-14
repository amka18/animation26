#pragma once
#include <render_system/export.hpp>

#include <Vulkan.hpp>
#include <glm/glm.hpp>

namespace tide::render_system
{

struct RENDER_SYSTEM_API Vertex final
{
  glm::vec3 position;
  glm::vec3 normal;
  glm::vec2 texCoord;
  glm::uvec4 boneIndices;
  glm::vec4 boneWeights;

public:
  static std::vector<vk::VertexInputBindingDescription> GetBindingDescriptions()
  {
    return {{0, sizeof(Vertex), vk::VertexInputRate::eVertex}};
  }

  static std::vector<vk::VertexInputAttributeDescription> GetAttributeBindingDescriptions()
  {
    return {
      vk::VertexInputAttributeDescription(
        0, 0, vk::Format::eR32G32B32Sfloat, offsetof(Vertex, position)),
      vk::VertexInputAttributeDescription(
        1, 0, vk::Format::eR32G32B32Sfloat, offsetof(Vertex, normal)),
      vk::VertexInputAttributeDescription(
        2, 0, vk::Format::eR32G32Sfloat, offsetof(Vertex, texCoord)),
      vk::VertexInputAttributeDescription(
        3, 0, vk::Format::eR32G32B32A32Uint, offsetof(Vertex, boneIndices)),
      vk::VertexInputAttributeDescription(
        4, 0, vk::Format::eR32G32B32A32Sfloat, offsetof(Vertex, boneWeights))};
  }
};

struct RENDER_SYSTEM_API Vertex3d final
{
  glm::vec3 position;
  glm::vec3 normal;
  glm::vec2 texCoord;

public:
  static std::vector<vk::VertexInputBindingDescription> GetBindingDescriptions()
  {
    return {{0, sizeof(Vertex3d), vk::VertexInputRate::eVertex}};
  }

  static std::vector<vk::VertexInputAttributeDescription> GetAttributeBindingDescriptions()
  {
    return {
      vk::VertexInputAttributeDescription(
        0, 0, vk::Format::eR32G32B32Sfloat, offsetof(Vertex3d, position)),
      vk::VertexInputAttributeDescription(
        1, 0, vk::Format::eR32G32B32Sfloat, offsetof(Vertex3d, normal)),
      vk::VertexInputAttributeDescription(
        2, 0, vk::Format::eR32G32Sfloat, offsetof(Vertex3d, texCoord))};
  }
};

struct RENDER_SYSTEM_API Vertex2d final
{
  glm::vec3 position;
  glm::vec2 texCoord;

public:
  static std::vector<vk::VertexInputBindingDescription> GetBindingDescriptions()
  {
    return {{0, sizeof(Vertex2d), vk::VertexInputRate::eVertex}};
  }

  static std::vector<vk::VertexInputAttributeDescription> GetAttributeBindingDescriptions()
  {
    return {
      vk::VertexInputAttributeDescription(
        0, 0, vk::Format::eR32G32B32Sfloat, offsetof(Vertex2d, position)),
      vk::VertexInputAttributeDescription(
        1, 0, vk::Format::eR32G32Sfloat, offsetof(Vertex2d, texCoord))};
  }
};

} // namespace tide::render_system
