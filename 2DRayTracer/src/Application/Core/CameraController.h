#pragma once

#include "Camera.h"
#include "Application/Core/Timestep.h"

struct CameraProps {
	glm::vec3 Position;
	glm::vec3 Direction;
	glm::vec3 WorldUp;
	float Rotation;
	float FOV;
	float CameraSpeed;
	float CameraSensitivity;
	
	CameraProps(glm::vec3 position = glm::vec3(0.0f, 0.0f, 5.0f), glm::vec3 direction = glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f),
		float rotation = 0.0f, float fov = 45.0f, float cameraSpeed = 100.0f, float cameraSensitivity = 2.0f)
		:Position(position), Direction(direction), WorldUp(worldUp), Rotation(rotation), FOV(fov), CameraSpeed(cameraSpeed), CameraSensitivity(cameraSensitivity) {
	};
};

class CameraController
{
public:
	CameraController(const CameraProps& cameraProps = CameraProps());
	~CameraController();

	void OnUpdate(Timestep ts);
	
	inline const Camera& GetCamera() const { return *m_Camera.get(); }
	inline float GetCameraSensitivity() const { return m_CameraSensitivity; }
	inline float GetCameraSpeed() const { return m_CameraSpeed; }
	
	inline void SetCameraSensitivity(float sens) { m_CameraSensitivity = sens; }
	inline void SetCameraSpeed(float speed) { m_CameraSpeed = speed; }

private:
	std::unique_ptr<Camera> m_Camera;
	glm::vec3 m_CurrentCameraPosition;
	float m_CameraSensitivity, m_CameraSpeed;	
	float m_LastMouseX, m_LastMouseY;
};

