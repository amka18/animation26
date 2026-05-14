#pragma once
#include "ozz/animation/runtime/animation.h"
#include "ozz/animation/runtime/sampling_job.h"
#include "ozz/animation/runtime/skeleton.h"
#include "ozz/base/containers/vector.h"
#include "ozz/base/maths/soa_transform.h"
#include "ozz/base/memory/unique_ptr.h"
#include <animation_system/export.hpp>

#include <SceneManager.hpp>
#include <SceneObject.hpp>
#include <ModelAsset.hpp>

#include <memory>


namespace tide::animation_sytem
{

struct SkeletonData
{
  std::string name;
  ozz::unique_ptr<ozz::animation::Skeleton> ozzSkeleton;
};

struct AnimationData
{
  std::string name;
  std::uint32_t skeletonID;
  ozz::unique_ptr<ozz::animation::Animation> ozzAnimation;
};

struct Binding
{
  std::uint32_t skeletonBoneID;
  std::uint32_t sceneNodeID;
};

struct AnimationInstance
{
  std::uint32_t skeletonID;

  std::uint32_t animationID;

  scene_manager::SceneObject* sceneObject;
  std::vector<Binding> bindings;

  std::uint32_t currentTime{};

  float speed = 1.0f;

  ozz::vector<ozz::math::SoaTransform> soaLocalTransform;
  std::unique_ptr<ozz::animation::SamplingJob::Context> samplingContext;
  ozz::animation::SamplingJob samplingJob{};
};


class ANIMATION_SYSTEM_API AnimationSystem final
{
public:
  AnimationSystem() = default;
  ~AnimationSystem();

  AnimationSystem(const AnimationSystem&) = delete;
  AnimationSystem& operator=(const AnimationSystem&) = delete;

  AnimationSystem(AnimationSystem&&) = delete;
  AnimationSystem& operator=(AnimationSystem&&) = delete;

public:
  std::uint32_t LoadSkeleton(const std::string& path, const std::string& name);
  std::uint32_t LoadAnimation(
    const std::string& path, std::uint32_t skeletonID, const std::string& name);
  std::uint32_t CreateAnimationInstance(
    std::uint32_t sceneObjectID, std::uint32_t skeletonID, std::uint32_t animationID);

public:
  void Update(float dt);

private:
  std::vector<SkeletonData> m_skeletons;
  std::vector<AnimationData> m_animations;

  std::vector<AnimationInstance> m_animationInstances;
};

extern ANIMATION_SYSTEM_API AnimationSystem* g_animationSystem;
} // namespace tide::animation_sytem
