#include "ozz/animation/runtime/animation.h"
#include <ModelBaker.hpp>
#include <Vertex.hpp>
#include <FileManager.hpp>
#include <AnimationSystem.hpp>
#include <ModelAsset.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <ozz/animation/offline/animation_builder.h>
#include <ozz/animation/offline/skeleton_builder.h>
#include <ozz/animation/offline/raw_animation.h>
#include <ozz/animation/offline/raw_skeleton.h>
#include <ozz/base/memory/unique_ptr.h>
#include <ozz/base/containers/string.h>
#include <ozz/base/io/archive.h>
#include <ozz/base/io/stream.h>
#include <ozz/base/maths/quaternion.h>

#include <array>
#include <memory>
#include <string>
#include <stack>
#include <unordered_map>

#include <glm/gtc/quaternion.hpp>

namespace tide::editor
{

std::unique_ptr<render_system::ModelAsset> ModelBaker::BakedModel(const std::filesystem::path& path)
{
  std::string finalModelPath = path.string();
  std::string finalModelName = path.stem().string();

  spdlog::info("");
  spdlog::info("baked_model: model path: {}", finalModelPath);
  spdlog::info("baked_model: model name: {}", finalModelName);

  const aiScene* scene = ReadFile(path);
  assert(scene);

  struct ModelParams
  {
    std::uint32_t totalVertices{};
    std::uint32_t totalVerticesWithBone{};

    std::uint32_t totalIndices{};

    std::uint32_t totalMeshes{};
    std::uint32_t skinnedMeshCount{};

    std::uint32_t totalMaterials{};

    std::uint32_t totalBones{};
  } modelParams;

  {
    modelParams.totalMeshes = scene->mNumMeshes;

    // just an estimate of the number of bones
    if (scene->mNumMeshes)
    {
      modelParams.totalBones = scene->mMeshes[0]->mNumBones;
    }

    for (std::uint32_t meshInd = 0; meshInd < scene->mNumMeshes; meshInd++)
    {
      aiMesh* mesh = scene->mMeshes[meshInd];

      modelParams.totalVertices += mesh->mNumVertices;

      if (mesh->HasBones())
      {
        modelParams.totalVerticesWithBone += mesh->mNumVertices;
        modelParams.skinnedMeshCount++;
      }

      for (std::uint32_t faceInd = 0; faceInd < mesh->mNumFaces; faceInd++)
      {
        modelParams.totalIndices += mesh->mFaces[faceInd].mNumIndices;
      }
    }

    modelParams.totalMaterials = scene->mNumMaterials;

    spdlog::info(
      std::format("baked_model: model_params: total_vertices: {}", modelParams.totalVertices));
    spdlog::info(
      std::format(
        "baked_model: model_params: total_vertices_with_bone: {}",
        modelParams.totalVerticesWithBone));
    spdlog::info(
      std::format("baked_model: model_params: total_indices: {}", modelParams.totalIndices));
    spdlog::info(
      std::format("baked_model: model_params: total_meshes: {}", modelParams.totalMeshes));
    spdlog::info(
      std::format(
        "baked_model: model_params: skinned_mesh_count: {}", modelParams.skinnedMeshCount));
    spdlog::info(
      std::format("baked_model: model_params: total_materials: {}", modelParams.totalMaterials));
  }

  std::vector<render_system::Vertex> finalVertices;
  std::vector<std::uint16_t> finalIndices;
  std::vector<render_system::ModelAsset::MeshDesc> finalMeshDescs;
  std::vector<render_system::ModelAsset::MaterialDesc> finalMaterialDescs;
  std::vector<render_system::ModelAsset::BoneDesc> finalBoneDescs;

  finalVertices.reserve(modelParams.totalVertices);
  finalIndices.reserve(modelParams.totalIndices);
  finalMeshDescs.reserve(modelParams.totalMeshes);
  finalMaterialDescs.reserve(modelParams.totalMaterials);
  finalBoneDescs.reserve(modelParams.totalBones);

  std::unordered_map<std::string, std::uint32_t> boneNameToIDMap;
  boneNameToIDMap.reserve(modelParams.totalBones);

  //
  struct VertexBoneWeight
  {
    std::array<std::uint32_t, 4> boneIDs = {0, 0, 0, 0};
    std::array<float, 4> weights = {0.0f, 0.0f, 0.0f, 0.0f};
  };
  std::vector<VertexBoneWeight> vertexBoneData;
  vertexBoneData.reserve(modelParams.totalVerticesWithBone);

  std::vector<std::int32_t> vertexBoneDataOffsets;
  vertexBoneDataOffsets.reserve(modelParams.totalMeshes);

  for (std::uint32_t meshInd = 0; meshInd < scene->mNumMeshes; meshInd++)
  {
    aiMesh* mesh = scene->mMeshes[meshInd];

    std::int32_t vertexBoneDataOffset = -1;

    if (mesh->HasBones())
    {
      vertexBoneDataOffset = static_cast<std::int32_t>(vertexBoneData.size());
      assert(vertexBoneDataOffset >= 0);

      vertexBoneData.resize(vertexBoneData.size() + mesh->mNumVertices);

      for (std::uint32_t boneInd = 0; boneInd < mesh->mNumBones; boneInd++)
      {
        aiBone* bone = mesh->mBones[boneInd];

        std::uint32_t boneDescID = UINT32_MAX;

        auto it = boneNameToIDMap.find(bone->mName.C_Str());
        if (it == boneNameToIDMap.end())
        {
          boneDescID = finalBoneDescs.size();

          finalBoneDescs.push_back(
            {bone->mName.C_Str(), boneDescID, UINT32_MAX, ConvertToGlmMat4(bone->mOffsetMatrix)});

          boneNameToIDMap[bone->mName.C_Str()] = boneDescID;
        }
        else
        {
          boneDescID = it->second;
        }

        for (std::uint32_t weightInd = 0; weightInd < bone->mNumWeights; weightInd++)
        {
          assert(boneDescID < UINT32_MAX);

          aiVertexWeight vertexWeight = bone->mWeights[weightInd];

          if (vertexWeight.mWeight > 0.0)
          {
            VertexBoneWeight& vertexBoneWeight =
              vertexBoneData[vertexBoneDataOffset + vertexWeight.mVertexId];

            std::uint32_t minWeightInd = 0;
            float minWeightValue = vertexBoneWeight.weights[0];

            for (uint32_t vertexBoneInd = 1; vertexBoneInd < 4; vertexBoneInd++)
            {
              if (vertexBoneWeight.weights[vertexBoneInd] < minWeightValue)
              {
                minWeightInd = vertexBoneInd;
                minWeightValue = vertexBoneWeight.weights[vertexBoneInd];
              }
            }

            if (minWeightValue < vertexWeight.mWeight)
            {
              vertexBoneWeight.boneIDs[minWeightInd] = boneDescID;
              vertexBoneWeight.weights[minWeightInd] = vertexWeight.mWeight;
            }

            // TO DO sorting the weights
          }
        }
      }
    }

    vertexBoneDataOffsets.push_back(vertexBoneDataOffset);
  }

  modelParams.totalBones = finalBoneDescs.size();
  spdlog::info(std::format("baked_model: model_params: total_bones: {}", modelParams.totalBones));

  // TO DO separate geometry and materials
  for (std::uint32_t meshInd = 0; meshInd < scene->mNumMeshes; meshInd++)
  {
    aiMesh* mesh = scene->mMeshes[meshInd];

    render_system::ModelAsset::MeshDesc& meshDesc = finalMeshDescs.emplace_back();

    // material
    {
      aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];

      std::uint32_t materialDescID = finalMaterialDescs.size();

      render_system::ModelAsset::MaterialDesc& materialDesc = finalMaterialDescs.emplace_back();

      materialDesc.name = material->GetName().C_Str();

      aiString texturePath;
      if (AI_SUCCESS == material->GetTexture(aiTextureType_DIFFUSE, 0, &texturePath))
      {
        std::string imagePath = path.parent_path().string() + "/MCG_diff.jpg";

        int width = 0, height = 0, channelsImage = 0;
        unsigned char* imageData =
          stbi_load(imagePath.c_str(), &width, &height, &channelsImage, STBI_rgb_alpha);

        assert(imageData);
        assert(width);
        assert(height);

        materialDesc.textureDesc.size =
          glm::uvec2(static_cast<std::uint32_t>(width), static_cast<std::uint32_t>(width));

        std::uint32_t imageSizeBytes = 4 * width * height;

        materialDesc.textureDesc.imageData.resize(imageSizeBytes);
        std::memcpy(materialDesc.textureDesc.imageData.data(), imageData, imageSizeBytes);

        stbi_image_free(imageData);
      }

      aiColor4D color;
      if (AI_SUCCESS == material->Get(AI_MATKEY_COLOR_DIFFUSE, color))
      {
        materialDesc.color = glm::u8vec4(
          static_cast<uint8_t>(color.r * 255.0f),
          static_cast<uint8_t>(color.g * 255.0f),
          static_cast<uint8_t>(color.b * 255.0f),
          static_cast<uint8_t>(color.a * 255.0f));
      }
      else
      {
        materialDesc.color = glm::u8vec4(255, 255, 255, 255);
      }

      meshDesc.materialDescID = materialDescID;
    }

    meshDesc.firstVertex = finalVertices.size();

    for (std::uint32_t vertexInd = 0; vertexInd < mesh->mNumVertices; vertexInd++)
    {
      render_system::Vertex& vertex = finalVertices.emplace_back();

      // position
      {
        aiVector3D position = mesh->mVertices[vertexInd];
        vertex.position = glm::vec3(position.x, position.y, position.z);
      }

      // normal
      assert(mesh->HasNormals());
      {
        aiVector3D normal = mesh->mNormals[vertexInd];
        vertex.normal = glm::vec3(normal.x, normal.y, normal.z);
      }

      // texCoord
      if (mesh->HasTextureCoords(0))
      {
        aiVector3D texCoord = mesh->mTextureCoords[0][vertexInd];
        vertex.texCoord = glm::vec2(texCoord.x, texCoord.y);
      }
      else
      {
        vertex.texCoord = glm::vec2(0.0, 0.0);
      }

      // bone
      if (mesh->HasBones())
      {
        assert(vertexBoneDataOffsets[meshInd] >= 0);
        std::uint32_t vertexBoneDataOffset =
          static_cast<std::uint32_t>(vertexBoneDataOffsets[meshInd]);

        for (std::uint32_t boneID = 0; boneID < 4; boneID++)
        {
          vertex.boneIndices[boneID] =
            vertexBoneData[vertexBoneDataOffset + vertexInd].boneIDs[boneID];

          vertex.boneWeights[boneID] =
            vertexBoneData[vertexBoneDataOffset + vertexInd].weights[boneID];
        }
      }
      else
      {
        vertex.boneIndices = {0, 0, 0, 0};
        vertex.boneWeights = {0.0f, 0.0f, 0.0f, 0.0f};
      }
    }

    meshDesc.firstIndex = finalIndices.size();

    {
      std::uint32_t indexCount = 0;
      for (std::uint32_t faceInd = 0; faceInd < mesh->mNumFaces; faceInd++)
      {
        aiFace face = mesh->mFaces[faceInd];

        indexCount += face.mNumIndices;

        for (std::uint32_t indexInd = 0; indexInd < face.mNumIndices; indexInd++)
        {
          finalIndices.push_back(face.mIndices[indexInd]);
        }
      }

      meshDesc.indexCount = indexCount;
    }
  }

  // estimate and reserve the number of nodes
  std::vector<render_system::ModelAsset::NodeDesc> finalNodeDescs;
  std::vector<render_system::ModelAsset::MeshAttachmentDesc> finalMeshAttachmentDescs;
  std::unordered_map<std::string, std::uint32_t> nodeNameToIDMap;

  struct NodeStackFrame
  {
    aiNode* node;
    std::uint32_t depth;
    std::uint32_t parentNodeID;
  };

  std::stack<NodeStackFrame> nodeStack;

  std::uint32_t finalRootNodeDescID = finalNodeDescs.size();

  aiNode* rootNode = scene->mRootNode;
  assert(rootNode);
  nodeStack.push({rootNode, 0, UINT32_MAX});

  while (!nodeStack.empty())
  {
    NodeStackFrame frame = nodeStack.top();
    aiNode* node = frame.node;

    std::uint32_t nodeDescID = finalNodeDescs.size();
    render_system::ModelAsset::NodeDesc& nodeDesc = finalNodeDescs.emplace_back();

    // set name
    if (!node->mName.Empty())
    {
      nodeDesc.name = std::string(node->mName.C_Str());
    }
    else
    {
      nodeDesc.name = "node_" + std::to_string(nodeDescID);
    }

    nodeDesc.nodeID = nodeDescID;

    nodeNameToIDMap[nodeDesc.name] = nodeDescID;

    // set attached meshes
    if (node->mNumMeshes)
    {
      for (std::uint32_t meshInd = 0; meshInd < node->mNumMeshes; meshInd++)
      {
        std::uint32_t meshAttachmentDescID = finalMeshAttachmentDescs.size();

        finalMeshAttachmentDescs.push_back(
          {node->mMeshes[meshInd], !scene->mMeshes[meshInd]->HasBones()});

        nodeDesc.meshAttachmentDescIDs.push_back(meshAttachmentDescID);
      }
    }

    // bone
    {
      auto it = boneNameToIDMap.find(node->mName.C_Str());

      if (it != boneNameToIDMap.end())
      {
        std::uint32_t boneDescID = it->second;

        render_system::ModelAsset::BoneDesc& boneDesc = finalBoneDescs[boneDescID];
        assert(boneDescID == boneDesc.boneID);

        nodeDesc.boneDescID = boneDescID;
        boneDesc.nodeDescID = nodeDescID;
      }
      else
      {
        nodeDesc.boneDescID = UINT32_MAX;
      }
    }

    // set local position
    {
      glm::vec3 position;
      glm::quat rotation;
      glm::vec3 scale;

      Decompose(ConvertToGlmMat4(node->mTransformation), position, rotation, scale);

      nodeDesc.localPosition = position;
      nodeDesc.localRotation = rotation;
      nodeDesc.localScale = scale;
    }

    {
      nodeDesc.parentID = frame.parentNodeID;

      if (frame.parentNodeID < UINT32_MAX)
      {
        finalNodeDescs[frame.parentNodeID].children.push_back(nodeDescID);
      }
    }

    nodeStack.pop();

    for (std::int32_t childInd = node->mNumChildren - 1; childInd >= 0; childInd--)
    {
      aiNode* child = node->mChildren[childInd];

      nodeStack.push({child, frame.depth + 1, nodeDescID});
    }
  }

  render_system::ModelAsset::SkeletonDesc finalSkeletonDesc;
  std::vector<std::string> skeletonBoneNames;
  {
    ozz::animation::offline::RawSkeleton rawSkeleton{};
    ozz::animation::offline::RawSkeleton::Joint& rootJoint = rawSkeleton.roots.emplace_back();

    render_system::ModelAsset::NodeDesc& rootNodeDesc = finalNodeDescs[finalRootNodeDescID];

    rootJoint.children = {};
    rootJoint.name = ozz::string(rootNodeDesc.name);
    rootJoint.transform.translation = {
      rootNodeDesc.localPosition.x, rootNodeDesc.localPosition.y, rootNodeDesc.localPosition.z};
    rootJoint.transform.rotation = {
      rootNodeDesc.localRotation.x,
      rootNodeDesc.localRotation.y,
      rootNodeDesc.localRotation.z,
      rootNodeDesc.localRotation.w};
    rootJoint.transform.scale = {
      rootNodeDesc.localScale.x, rootNodeDesc.localScale.y, rootNodeDesc.localScale.z};

    struct JointFrame
    {
      std::uint32_t nodeDescID;
      ozz::animation::offline::RawSkeleton::Joint* joint;
    };

    std::stack<JointFrame> jointStack;
    jointStack.push({finalRootNodeDescID, &rootJoint});

    while (!jointStack.empty())
    {
      JointFrame frame = jointStack.top();
      jointStack.pop();

      render_system::ModelAsset::NodeDesc& nodeDesc = finalNodeDescs[frame.nodeDescID];

      std::uint32_t childrenCount = nodeDesc.children.size();

      frame.joint->children.resize(childrenCount);

      for (std::int32_t childInd = childrenCount - 1; childInd >= 0; childInd--)
      {
        render_system::ModelAsset::NodeDesc& childNodeDesc =
          finalNodeDescs[nodeDesc.children[childInd]];

        ozz::animation::offline::RawSkeleton::Joint& childJoint = frame.joint->children[childInd];
        childJoint.name = ozz::string(childNodeDesc.name);
        childJoint.children = {};

        childJoint.transform.translation = {
          childNodeDesc.localPosition.x,
          childNodeDesc.localPosition.y,
          childNodeDesc.localPosition.z};
        childJoint.transform.rotation = {
          childNodeDesc.localRotation.x,
          childNodeDesc.localRotation.y,
          childNodeDesc.localRotation.z,
          childNodeDesc.localRotation.w};
        childJoint.transform.scale = {
          childNodeDesc.localScale.x, childNodeDesc.localScale.y, childNodeDesc.localScale.z};

        jointStack.push({nodeDesc.children[childInd], &childJoint});
      }
    }

    ozz::unique_ptr<ozz::animation::Skeleton> skeleton;
    ozz::animation::offline::SkeletonBuilder skeletonBuilder;

    assert(rawSkeleton.Validate());

    skeleton = skeletonBuilder(rawSkeleton);

    std::string skeletonPath =
      core::g_fileManager->GetEngineModelDir().string() + "/skeleton_" + finalModelName + ".ozz";

    {
      ozz::io::File file(skeletonPath.c_str(), "wb");
      assert(file.opened());
      ozz::io::OArchive archive(&file);
      archive << *skeleton;
      file.Close();
    }

    finalSkeletonDesc.ozzSkeletalPath = skeletonPath;

    finalSkeletonDesc.nodeIDs.reserve(skeleton->num_joints());
    skeletonBoneNames.reserve(skeleton->num_joints());

    for (std::uint32_t jointID = 0; jointID < skeleton->num_joints(); jointID++)
    {
      auto it = nodeNameToIDMap.find(skeleton->joint_names()[jointID]);

      assert(it != nodeNameToIDMap.end());

      finalSkeletonDesc.nodeIDs.push_back(it->second);

      skeletonBoneNames.push_back(skeleton->joint_names()[jointID]);
    }

    spdlog::info(
      std::format(
        "baked_model: skeleton_params: total_skeloton_bones: {}", skeleton->num_joints()));
  }


  render_system::ModelAsset::AnimationsDesc finalAnimationsDesc;

  if (scene->HasAnimations())
  {
    std::vector<ozz::unique_ptr<ozz::animation::Animation>> animations;
    animations.reserve(scene->mNumAnimations);

    ozz::animation::offline::AnimationBuilder animationBuilder;


    for (std::uint32_t animationInd = 0; animationInd < scene->mNumAnimations; animationInd++)
    {
      ozz::animation::offline::RawAnimation rawAnimation{};

      aiAnimation* animation = scene->mAnimations[animationInd];

      rawAnimation.name = animation->mName.C_Str();

      float ticksPerSecond =
        animation->mTicksPerSecond != 0 ? static_cast<float>(animation->mTicksPerSecond) : 24.0f;

      rawAnimation.duration = static_cast<float>(animation->mDuration) / ticksPerSecond;
      rawAnimation.tracks.resize(skeletonBoneNames.size());


      std::unordered_map<std::string, std::uint32_t> channelNameToIDMap;
      channelNameToIDMap.reserve(animation->mNumChannels);
      for (std::uint32_t channelInd = 0; channelInd < animation->mNumChannels; channelInd++)
      {
        aiNodeAnim* channel = animation->mChannels[channelInd];
        channelNameToIDMap[channel->mNodeName.C_Str()] = channelInd;
      }


      for (std::uint32_t skeletonBoneInd = 0; skeletonBoneInd < skeletonBoneNames.size();
           skeletonBoneInd++)
      {
        std::string skeletonBoneName = skeletonBoneNames[skeletonBoneInd];

        auto it = channelNameToIDMap.find(skeletonBoneName);

        if (it != channelNameToIDMap.end())
        {
          aiNodeAnim* channel = animation->mChannels[it->second];

          for (std::uint32_t positionKeyInd = 0; positionKeyInd < channel->mNumPositionKeys;
               positionKeyInd++)
          {
            auto positionKey = channel->mPositionKeys[positionKeyInd];

            float trackTime =
              static_cast<float>(positionKey.mTime) / ticksPerSecond / rawAnimation.duration;

            const ozz::animation::offline::RawAnimation::TranslationKey ozzPositionKey = {
              trackTime,
              ozz::math::Float3(positionKey.mValue.x, positionKey.mValue.y, positionKey.mValue.z)};

            rawAnimation.tracks[skeletonBoneInd].translations.push_back(ozzPositionKey);
          }

          for (std::uint32_t rotationKeyInd = 0; rotationKeyInd < channel->mNumRotationKeys;
               rotationKeyInd++)
          {
            auto rotationKey = channel->mRotationKeys[rotationKeyInd];

            float trackTime =
              static_cast<float>(rotationKey.mTime) / ticksPerSecond / rawAnimation.duration;

            const ozz::animation::offline::RawAnimation::RotationKey ozzRotationKey = {
              trackTime,
              ozz::math::Quaternion(
                rotationKey.mValue.x,
                rotationKey.mValue.y,
                rotationKey.mValue.z,
                rotationKey.mValue.w)};

            rawAnimation.tracks[skeletonBoneInd].rotations.push_back(ozzRotationKey);
          }

          for (std::uint32_t scaleKeyInd = 0; scaleKeyInd < channel->mNumScalingKeys; scaleKeyInd++)
          {
            auto scaleKey = channel->mScalingKeys[scaleKeyInd];

            float trackTime =
              static_cast<float>(scaleKey.mTime) / ticksPerSecond / rawAnimation.duration;

            const ozz::animation::offline::RawAnimation::ScaleKey ozzScaleKey = {
              trackTime,
              ozz::math::Float3(scaleKey.mValue.x, scaleKey.mValue.y, scaleKey.mValue.z)};

            rawAnimation.tracks[skeletonBoneInd].scales.push_back(ozzScaleKey);
          }
        }
        else
        {
          auto it = nodeNameToIDMap.find(skeletonBoneName);
          assert(it != nodeNameToIDMap.end());

          render_system::ModelAsset::NodeDesc& node = finalNodeDescs[it->second];

          ozz::animation::offline::RawAnimation::TranslationKey ozzPositionKey = {
            0.0f,
            ozz::math::Float3(node.localPosition.x, node.localPosition.y, node.localPosition.z)};
          rawAnimation.tracks[skeletonBoneInd].translations.push_back(ozzPositionKey);

          ozz::animation::offline::RawAnimation::RotationKey ozzRotationKey = {
            0.0f,
            ozz::math::Quaternion(
              node.localRotation.x,
              node.localRotation.y,
              node.localRotation.z,
              node.localRotation.w)};
          rawAnimation.tracks[skeletonBoneInd].rotations.push_back(ozzRotationKey);

          ozz::animation::offline::RawAnimation::ScaleKey ozzScaleKey = {
            0.0f, ozz::math::Float3(node.localScale.x, node.localScale.y, node.localScale.z)};
          rawAnimation.tracks[skeletonBoneInd].scales.push_back(ozzScaleKey);
        }
      }

      assert(rawAnimation.Validate());
      animations.push_back(std::move(animationBuilder(rawAnimation)));
    }

    std::string animationPath =
      core::g_fileManager->GetEngineModelDir().string() + "/animation_" + finalModelName + ".ozz";

    ozz::io::File file(animationPath.c_str(), "wb");
    assert(file.opened());
    ozz::io::OArchive archive(&file);

    for (auto& animation : animations)
    {
      archive << *animation;
    }

    finalAnimationsDesc.ozzAnimationCount = animations.size();
    finalAnimationsDesc.ozzAnimationPath = animationPath;
  }

  std::unique_ptr<render_system::ModelAsset> outputModelAsset =
    std::make_unique<render_system::ModelAsset>();
  outputModelAsset->name = finalModelName;
  outputModelAsset->path = finalModelPath;
  outputModelAsset->rootNodeDescID = finalRootNodeDescID;
  outputModelAsset->nodeDescs = std::move(finalNodeDescs);
  outputModelAsset->meshDescs = std::move(finalMeshDescs);
  outputModelAsset->meshAttachmentDescs = std::move(finalMeshAttachmentDescs);
  outputModelAsset->boneDescs = std::move(finalBoneDescs);
  outputModelAsset->skeletonDesc = std::move(finalSkeletonDesc);
  outputModelAsset->materialDescs = std::move(finalMaterialDescs);
  outputModelAsset->animationsDesc = std::move(finalAnimationsDesc);

  {
    std::vector<std::byte> finalBuffer;

    std::uint32_t totalVertexBytes = finalVertices.size() * sizeof(render_system::Vertex);
    std::uint32_t totalIndicesBytes = finalIndices.size() * sizeof(std::uint16_t);

    finalBuffer.resize(totalVertexBytes + totalIndicesBytes);

    outputModelAsset->vertexDescription = {0, totalVertexBytes};
    std::memcpy(finalBuffer.data(), finalVertices.data(), totalVertexBytes);

    outputModelAsset->indexDescription = {totalVertexBytes, totalIndicesBytes};
    std::memcpy(finalBuffer.data() + totalVertexBytes, finalIndices.data(), totalIndicesBytes);

    outputModelAsset->buffer = std::move(finalBuffer);
  }

  return outputModelAsset;
}


const aiScene* ModelBaker::ReadFile(const std::filesystem::path& path)
{
  std::u8string u8strPath = path.u8string();
  std::string strPath(reinterpret_cast<const char*>(u8strPath.data()), u8strPath.size());

  const aiScene* scene = m_importer.ReadFile(
    strPath.c_str(),
    aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_LimitBoneWeights |
      aiProcess_JoinIdenticalVertices | aiProcess_MakeLeftHanded | aiProcess_FlipWindingOrder |
      aiProcess_SortByPType);

  assert(scene);

  return scene;
}

glm::mat4 ModelBaker::ConvertToGlmMat4(aiMatrix4x4 mat4)
{
  glm::mat4 glmMat4 = glm::mat4(
    mat4.a1,
    mat4.b1,
    mat4.c1,
    mat4.d1,
    mat4.a2,
    mat4.b2,
    mat4.c2,
    mat4.d2,
    mat4.a3,
    mat4.b3,
    mat4.c3,
    mat4.d3,
    mat4.a4,
    mat4.b4,
    mat4.c4,
    mat4.d4);
  return glmMat4;
}

void ModelBaker::Decompose(
  const glm::mat4& matrix, glm::vec3& position, glm::quat& rotation, glm::vec3& scale)
{
  position = glm::vec3(matrix[3]);

  scale = glm::vec3(
    glm::length(glm::vec3(matrix[0])),
    glm::length(glm::vec3(matrix[0])),
    glm::length(glm::vec3(matrix[0])));

  glm::mat3 rotationMatrix{};
  rotationMatrix[0] = glm::vec3(matrix[0]) / scale.x;
  rotationMatrix[1] = glm::vec3(matrix[1]) / scale.y;
  rotationMatrix[2] = glm::vec3(matrix[2]) / scale.z;

  rotation = glm::quat_cast(rotationMatrix);
}

} // namespace tide::editor
