#pragma once

class Camera
{
public:
	Camera(glm::vec3 position, glm::vec3 direction, glm::vec3 up);
	~Camera();

	inline const glm::mat4& GetViewMatrix() { return m_ViewMatrix; }
	glm::vec3 m_Position, m_Direction, m_Up;
	glm::mat4 m_ViewMatrix;
	float m_FOV;
};

