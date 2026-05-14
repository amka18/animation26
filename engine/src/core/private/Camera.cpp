#include <Camera.hpp>

namespace tide::core
{

Camera* g_mainCamera = nullptr;

Camera::Camera(const CreateInfo& info)
  : m_zoom(info.zoom)
  , m_viewSize(info.viewSize)
  , m_resolution(info.resolution)
  , m_fov(info.fov)
  , m_near(info.nearPlane)
  , m_far(info.farPlane)
  , m_position(info.position)
  , m_rotation(glm::radians(info.rotation))
{
  UpdateVectors();

  UpdateAspect();
  UpdateViewMatrix();
  UpdateProjMatrix();
}

void Camera::Rotate(glm::vec2 angle)
{
  glm::vec3 rot = m_rotation + glm::vec3(glm::radians(angle), 0.0f);

  rot.x = glm::clamp(rot.x, -MAX_PITCH, MAX_PITCH);

  m_rotation = rot;

  UpdateVectors();
  UpdateViewMatrix();
}

void Camera::Rotate(glm::vec3 angle)
{
  glm::vec3 rot = m_rotation + glm::radians(angle);

  rot.x = glm::clamp(rot.x, -MAX_PITCH, MAX_PITCH);
  rot.z = glm::clamp(rot.z, -MAX_ROLL, MAX_ROLL);

  m_rotation = rot;

  UpdateVectors();
  UpdateViewMatrix();
}

void Camera::SetRotation(glm::vec3 angle)
{
  m_rotation = glm::radians(angle);

  UpdateVectors();
  UpdateViewMatrix();
}

void Camera::UpdateVectors()
{
  glm::mat4 rotationMatrix = glm::mat4(1.0f);
  rotationMatrix = glm::rotate(rotationMatrix, m_rotation.y, glm::vec3(0, 1, 0));
  rotationMatrix = glm::rotate(rotationMatrix, m_rotation.x, glm::vec3(1, 0, 0));
  rotationMatrix = glm::rotate(rotationMatrix, m_rotation.z, glm::vec3(0, 0, 1));

  m_front = rotationMatrix * glm::vec4(0.0f, 0.0f, 1.0f, 0.0f);
  m_right = glm::normalize(glm::cross(m_front, glm::vec3(0.0f, 1.0f, 0.0f)));
  m_up = glm::cross(m_right, m_front);
}

void Camera::UpdateAspect()
{
  m_aspect = static_cast<float>(m_resolution.x) / static_cast<float>(m_resolution.y);
}

void Camera::SetResolution(glm::uvec2 resolution)
{
  m_resolution = resolution;
  UpdateAspect();
  UpdateProjMatrix();
}

void Camera::SetViewSize(float viewSize)
{
  m_viewSize = viewSize;
  UpdateProjMatrix();
}
void Camera::SetZoom(float zoom)
{
  m_zoom = zoom;
  UpdateViewMatrix();
}

void Camera::UpdateViewMatrix()
{
  m_viewMatrix = glm::lookAt(m_position, m_position + m_front, m_up);
}

void Camera::UpdateProjMatrix()
{
  m_projMatrix = glm::perspective(glm::radians(m_fov), m_aspect, m_near, m_far);
}


void Camera::Move(glm::vec3 offset)
{
  m_position += offset;
  UpdateViewMatrix();
}

} // namespace tide::core
