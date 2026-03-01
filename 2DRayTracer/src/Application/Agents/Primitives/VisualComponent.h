#pragma once
#include "pch.h"

#include "2DRayTracer/src/Application/Core/Renderer/RendererBackend/Texture.h"

class VisualComponent {
public:
	Texture m_Texture;
	glm::vec3 m_SpriteColor{ 1.0f };
};