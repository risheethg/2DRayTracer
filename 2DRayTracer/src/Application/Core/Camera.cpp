#include "pch.h"
#include "Camera.h"

Camera::Camera(glm::vec3 position, glm::vec3 direction, glm::vec3 up) 
	: m_Position(position), m_Direction(direction), m_Up(up), m_ViewMatrix(glm::mat4(0.0f)) {

}

Camera::~Camera() {

}

