#pragma once

#include "pch.h"

class TransformComponent
{
public:
	void CalculateModelMatrix() {
		m_ModelMatrix = glm::translate(m_ModelMatrix, m_Position);
		m_ModelMatrix = glm::rotate(m_ModelMatrix, glm::radians(m_Rotation), glm::vec3(0.0f, 0.0f, 1.0f));
		m_ModelMatrix = glm::scale(m_ModelMatrix, glm::vec3(m_Scale));
	}
public:
	glm::vec3 m_Position;
	float m_Scale, m_Rotation;
	glm::mat4 m_ModelMatrix { 1.0f };
};  

