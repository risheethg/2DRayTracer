#include "pch.h"
#include "CameraController.h"

#include "Application/Core/Input.h"

CameraController::CameraController(const CameraProps& cameraProps)
	: m_Camera(std::make_unique<Camera>(cameraProps.Position, cameraProps.Direction, cameraProps.WorldUp, cameraProps.Rotation, cameraProps.FOV)), 
	m_CurrentCameraPosition(cameraProps.Position), m_CameraSpeed(cameraProps.CameraSpeed), m_CameraSensitivity(cameraProps.CameraSensitivity), m_LastMouseX(0), m_LastMouseY(0) {
	LOG_CORE_INFO("Camera Controller and Camera Created with with the following properties : \n\tPosition : [{0}, {1}, {2}], \n\tDirection : [{3}, {4}, {5}] \n\tUp : [{6}, {7}, {8}]\n", 
		m_Camera->GetPosition().x, m_Camera->GetPosition().y, m_Camera->GetPosition().z, 
		m_Camera->GetDirection().x, m_Camera->GetDirection().y, m_Camera->GetDirection().z, 
		m_Camera->GetUp().x, m_Camera->GetUp().y, m_Camera->GetUp().z);
}

CameraController::~CameraController() {
	
}

void CameraController::OnUpdate(Timestep ts) {

	// Movement Code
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

	// Scroll control code
	if (Input::IsKeyPressed(GLFW_KEY_Q)) {
		m_CurrentCameraPosition.z -= m_CameraSpeed * ts;
	}
	if (Input::IsKeyPressed(GLFW_KEY_E)) {
		m_CurrentCameraPosition.z += m_CameraSpeed * ts;
	}

	//LOG_CORE_TRACE("Camera Controller has updated Camera position \n\tPosition : [{0}, {1}, {2}]", m_Camera->GetPosition().x, m_Camera->GetPosition().y, m_Camera->GetPosition().z);
	m_Camera->SetPosition(m_CurrentCameraPosition);
}