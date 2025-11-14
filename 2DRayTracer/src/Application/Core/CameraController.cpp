#include "pch.h"
#include "CameraController.h"

#include "Application/Core/Input.h"

CameraController::CameraController(const CameraProps& cameraProps)
	: m_Camera(std::make_unique<Camera>(cameraProps.Position, cameraProps.Direction, cameraProps.WorldUp, cameraProps.Rotation, cameraProps.FOV)), 
	m_CurrentCameraPosition(cameraProps.Direction), m_CameraSpeed(cameraProps.CameraSpeed), m_CameraSensitivity(cameraProps.CameraSensitivity), m_LastMouseX(0), m_LastMouseY(0) {
	
}

CameraController::~CameraController() {
	
}

void CameraController::OnUpdate(Timestep ts) {
	if (Input::IsKeyPressed(GLFW_KEY_W)) {
		m_CurrentCameraPosition.y += m_CameraSpeed * ts;
	}
	if (Input::IsKeyPressed(GLFW_KEY_S)) {
		m_CurrentCameraPosition.y -= m_CameraSpeed * ts;
	}
	if (Input::IsKeyPressed(GLFW_KEY_A)) {
		m_CurrentCameraPosition.x -= m_CameraSpeed * ts;
	}
	if (Input::IsKeyPressed(GLFW_KEY_D)) {
		m_CurrentCameraPosition.x += m_CameraSpeed * ts;
	}

	m_Camera->SetPosition(m_CurrentCameraPosition);
}