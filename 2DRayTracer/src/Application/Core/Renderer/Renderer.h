#pragma once

#include "glm/glm.hpp"

#include "RendererBackend/VertexBuffer.h"
#include "RendererBackend/IndexBuffer.h"
#include "RendererBackend/VertexAttrib.h"
#include "RendererBackend/Shaders/Shader.h"


class RT_API Renderer
{
public:
	Renderer();
	~Renderer();

	void Init();
	void Shutdown();
    void DrawTriangle(float* vertices, unsigned int dataSize);
	void DrawCircle(float radius);
private:
    unsigned int m_RendererID;
    unsigned int m_VertexBuffer, m_VertexArrayObject;

};
