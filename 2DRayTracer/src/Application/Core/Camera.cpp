#include "pch.h"
#include "Camera.h"

Camera::Camera(glm::vec3 position, glm::vec3 direction, glm::vec3 up, float rotation, float fov) 
	: m_Position(position), m_Direction(direction), m_Up(up), m_Rotation(rotation),  m_FOV(fov) {
	glm::vec3 target = m_Position + m_Direction;
	m_ViewMatrix = glm::lookAt(m_Position, target, m_Up);
}

Camera::~Camera() {

}

void Camera::RecalculateViewMatrix()
{
	glm::vec3 target = m_Position + m_Direction;
	m_ViewMatrix = glm::lookAt(m_Position, target, m_Up);
}

