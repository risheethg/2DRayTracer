#pragma once

#include "Camera.h"

struct CameraProps {
	glm::vec3 Position;
	glm::vec3 Direction;
	glm::vec3 WorldUp;
	
	CameraProps(glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3 direction = glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f))
		:Position(position), Direction(direction), WorldUp(worldUp) {
	};
};

class CameraController
{
public:
	CameraController(const CameraProps& cameraProps = CameraProps());
	~CameraController();

	void OnUpdate();
	
	inline float GetCameraSensitivity() const { return m_CameraSensitivity; }
	inline float GetCameraSpeed() const { return m_CameraSpeed; }
	
	inline void SetCameraSensitivity(float sens) { m_CameraSensitivity = sens; }
	inline void SetCameraSpeed(float speed) { m_CameraSpeed = speed; }
private:
	float m_CameraSensitivity, m_CameraSpeed;
	std::unique_ptr<Camera> m_Camera;
};

