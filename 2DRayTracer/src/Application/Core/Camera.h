#pragma once

class Camera
{
public:
	Camera(glm::vec3 position, glm::vec3 direction, glm::vec3 up, float rotation, float fov);
	~Camera();

	void RecalculateViewMatrix();

	inline glm::vec3 GetPosition() const { return m_Position; }
	inline glm::vec3 GetDirection() const { return m_Direction; }
	inline glm::vec3 GetUp() const { return m_Up; }
	inline const glm::mat4& GetViewMatrix() const { return m_ViewMatrix; }
	inline float GetFOV() const { return m_FOV; }

	inline void SetPosition(const glm::vec3& position) { m_Position = position; RecalculateViewMatrix(); }
	inline void SetDirection(const glm::vec3& direction) { m_Direction = direction; RecalculateViewMatrix(); }
	inline void SetViewMatrix(const glm::mat4& vm) { m_ViewMatrix = vm; }
	inline void SetFOV(const float fov) { m_FOV = fov; }

private:
	glm::vec3 m_Position, m_Direction, m_Up;
	glm::mat4 m_ViewMatrix;
	float m_Rotation, m_FOV;
};

