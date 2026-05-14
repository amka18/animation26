
#include "SceneManager.hpp"
#include "ozz/animation/runtime/animation.h"
#include "ozz/animation/runtime/skeleton.h"
#include "ozz/base/io/archive.h"
#include "ozz/base/io/stream.h"
#include "ozz/base/memory/unique_ptr.h"
#include <AnimationSystem.hpp>

#include <glm/glm.hpp>
#include <memory>

namespace tide::animation_sytem
{

AnimationSystem* g_animationSystem = nullptr;

std::uint32_t AnimationSystem::LoadSkeleton(const std::string& path, const std::string& name)
{
  assert(!path.empty());

  std::uint32_t skeletonID = m_skeletons.size();

  SkeletonData& skeletonData = m_skeletons.emplace_back();
  skeletonData.ozzSkeleton = ozz::make_unique<ozz::animation::Skeleton>();

  ozz::io::File skeletonFile(path.c_str(), "rb");
  assert(skeletonFile.opened());
  ozz::io::IArchive skeletonArchive(&skeletonFile);
  skeletonArchive >> *skeletonData.ozzSkeleton;
  skeletonFile.Close();

  skeletonData.name = name;

  spdlog::info("animation_system: loaded skeleton: path: {}", path);

  return skeletonID;
}

std::uint32_t AnimationSystem::LoadAnimation(
  const std::string& path, std::uint32_t skeletonID, const std::string& name)
{
  assert(!path.empty());
  assert(skeletonID < m_skeletons.size());

  std::uint32_t animationID = m_animations.size();

  AnimationData& animationData = m_animations.emplace_back();
  animationData.ozzAnimation = ozz::make_unique<ozz::animation::Animation>();

  ozz::io::File animationFile(path.c_str(), "rb");
  assert(animationFile.opened());
  ozz::io::IArchive animationArchive(&animationFile);
  animationArchive >> *animationData.ozzAnimation;
  animationFile.Close();

  animationData.name = name;

  ozz::animation::Skeleton& skeleton = *m_skeletons[skeletonID].ozzSkeleton;
  assert(
    m_skeletons[skeletonID].ozzSkeleton->num_joints() == animationData.ozzAnimation->num_tracks());

  animationData.skeletonID = skeletonID;

  spdlog::info("animation_system: loaded animation: path: {}", path);

  return animationID;
}

std::uint32_t AnimationSystem::CreateAnimationInstance(
  std::uint32_t sceneObjectID, std::uint32_t skeletonID, std::uint32_t animationID)
{
  assert(skeletonID < m_skeletons.size());

  std::uint32_t instanceID = m_animationInstances.size();

  AnimationInstance& animationInstance = m_animationInstances.emplace_back();
  animationInstance.skeletonID = skeletonID;
  animationInstance.animationID = animationID;
  animationInstance.sceneObject = scene_manager::g_sceneManager->GetSceneObject(sceneObjectID);

  const ozz::animation::Skeleton& skeleton = *m_skeletons[skeletonID].ozzSkeleton;

  animationInstance.bindings.reserve(skeleton.num_joints());

  for (std::uint32_t skeletonBoneID = 0; skeletonBoneID < skeleton.num_joints(); skeletonBoneID++)
  {
    std::uint32_t sceneNodeID =
      animationInstance.sceneObject->GetNodeID(skeleton.joint_names()[skeletonBoneID]);
    if (sceneNodeID < UINT32_MAX)
    {
      animationInstance.bindings.push_back({skeletonBoneID, sceneNodeID});
    }
  }

  animationInstance.currentTime = 0.0f;

  animationInstance.soaLocalTransform.resize(skeleton.num_soa_joints());

  animationInstance.samplingContext = std::make_unique<ozz::animation::SamplingJob::Context>();
  animationInstance.samplingContext->Resize(
    m_animations[animationInstance.animationID].ozzAnimation->num_tracks());

  animationInstance.samplingJob.animation =
    m_animations[animationInstance.animationID].ozzAnimation.get();
  animationInstance.samplingJob.context = animationInstance.samplingContext.get();
  animationInstance.samplingJob.output = ozz::make_span(animationInstance.soaLocalTransform);
  animationInstance.samplingJob.ratio = 0.0f;

  return instanceID;
}

AnimationSystem::~AnimationSystem()
{
  m_skeletons.clear();
  m_animations.clear();
  m_animationInstances.clear();
}


void AnimationSystem::Update(float dt)
{
  m_animationInstances[0].samplingJob.ratio += dt /
    m_animations[m_animationInstances[0].animationID].ozzAnimation->duration() *
    m_animationInstances[0].speed;

  if (m_animationInstances[0].samplingJob.ratio >= 1.0)
  {
    m_animationInstances[0].samplingJob.ratio =
      fmod(m_animationInstances[0].samplingJob.ratio, 1.0);
  }

  m_animationInstances[0].samplingJob.Run();

  for (auto& binding : m_animationInstances[0].bindings)
  {
    std::uint32_t saoBoneID = binding.skeletonBoneID / 4;
    std::uint32_t lane = binding.skeletonBoneID % 4;

    ozz::math::Float4 position;
    position.x = m_animationInstances[0].soaLocalTransform[saoBoneID].translation.x[lane];
    position.y = m_animationInstances[0].soaLocalTransform[saoBoneID].translation.y[lane];
    position.z = m_animationInstances[0].soaLocalTransform[saoBoneID].translation.z[lane];

    ozz::math::Quaternion rotation;
    rotation.w = m_animationInstances[0].soaLocalTransform[saoBoneID].rotation.w[lane];
    rotation.x = m_animationInstances[0].soaLocalTransform[saoBoneID].rotation.x[lane];
    rotation.y = m_animationInstances[0].soaLocalTransform[saoBoneID].rotation.y[lane];
    rotation.z = m_animationInstances[0].soaLocalTransform[saoBoneID].rotation.z[lane];

    ozz::math::Float3 scale;
    scale.x = m_animationInstances[0].soaLocalTransform[saoBoneID].scale.x[lane];
    scale.y = m_animationInstances[0].soaLocalTransform[saoBoneID].scale.y[lane];
    scale.z = m_animationInstances[0].soaLocalTransform[saoBoneID].scale.z[lane];

    m_animationInstances[0].sceneObject->SetNodeLocalTransform(
      binding.sceneNodeID,
      glm::vec3(position.x, position.y, position.z),
      glm::quat(rotation.w, rotation.x, rotation.y, rotation.z),
      glm::vec3(scale.x, scale.y, scale.z));
  }
}

} // namespace tide::animation_sytem
