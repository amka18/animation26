#pragma once
#include <core/export.hpp>

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <spdlog/spdlog.h>


namespace tide::core
{

constexpr float MAX_PITCH = glm::radians(89.0f);
constexpr float MAX_ROLL = glm::radians(45.0f);

class CORE_API Camera final
{
public:
  struct CreateInfo
  {
    float zoom = 1.0f;
    float viewSize = 10.0f;
    glm::uvec2 resolution;

    float fov = 60.0f;
    float nearPlane = 1.0f;
    float farPlane = 100.0f;

    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 rotation = glm::vec3(0.0f);
  };
  Camera(const CreateInfo& info);

  Camera() = delete;

  Camera(const Camera&) = delete;
  Camera& operator=(const Camera&) = delete;

  Camera(Camera&&) = delete;
  Camera& operator=(Camera&&) = delete;

public:
  glm::vec3 GetFront() const { return m_front; }
  glm::vec3 GetRight() const { return m_right; }
  glm::vec3 GetUp() const { return m_up; }
  glm::mat4 GetProjMatrix() const { return m_projMatrix; }
  glm::mat4 GetViewMatrix() const { return m_viewMatrix; }
  glm::mat4 GetProjViewMatrix() const { return m_projMatrix * m_viewMatrix; }
  glm::vec3 GetPosition() const { return m_position; }


public:
  void SetResolution(glm::uvec2 resolution);
  void SetViewSize(float viewSize);
  void SetZoom(float zoom);

public:
  void Move(glm::vec3 offset);
  void Rotate(glm::vec2 angle);
  void Rotate(glm::vec3 angle);
  void SetRotation(glm::vec3 angle);

private:
  void UpdateVectors();
  void UpdateAspect();
  void UpdateViewMatrix();
  void UpdateProjMatrix();

private:
  float m_zoom{1.0f};
  float m_viewSize{};
  glm::uvec2 m_resolution{};

  float m_fov{60.0f};
  float m_near{0.1f};
  float m_far{100.0f};
  float m_aspect{1.0f};

  glm::vec3 m_front = glm::vec3(0.0f, 0.0f, 1.0f);
  glm::vec3 m_right = glm::vec3(1.0f, 0.0f, 0.0f);
  glm::vec3 m_up = glm::vec3(0.0f, 1.0f, 0.0f);

  glm::mat4 m_viewMatrix{1.0f};
  glm::mat4 m_projMatrix{1.0f};

  glm::vec3 m_position{0.0f};
  glm::vec3 m_rotation{0.0f, 0.0f, 0.0f};
};

extern CORE_API Camera* g_mainCamera;
} // namespace tide::core
