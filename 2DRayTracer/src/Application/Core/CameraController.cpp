#include "pch.h"
#include "CameraController.h"

CameraController::CameraController(const CameraProps& cameraProps) {
	m_Camera = std::make_unique<Camera>(cameraProps.Position, cameraProps.Direction, cameraProps.WorldUp);
}

CameraController::~CameraController() {

}

void CameraController::OnUpdate() {

}