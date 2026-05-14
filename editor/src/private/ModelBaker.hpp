#pragma once
#include <ModelAsset.hpp>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <filesystem>
#include <memory>

#include <spdlog/spdlog.h>


namespace tide::editor
{
class ModelBaker final
{
public:
  ModelBaker() = default;

  ModelBaker(const ModelBaker&) = delete;
  ModelBaker& operator=(const ModelBaker&) = delete;

  ModelBaker(ModelBaker&&) = delete;
  ModelBaker& operator=(ModelBaker&&) = delete;

public:
  std::unique_ptr<render_system::ModelAsset> BakedModel(const std::filesystem::path& path);

private:
  const aiScene* ReadFile(const std::filesystem::path& path);
  glm::mat4 ConvertToGlmMat4(aiMatrix4x4 mat4);
  void Decompose(
    const glm::mat4& matrix, glm::vec3& position, glm::quat& rotation, glm::vec3& scale);

private:
  Assimp::Importer m_importer;
};

} // namespace tide::editor
