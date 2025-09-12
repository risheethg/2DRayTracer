#pragma once

#include "glm.hpp"

#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "VertexAttrib.h"
#include "Shader.h"


class Renderer
{
public:
	Renderer();
	~Renderer();

	void Init();
	void Shutdown();
    void DrawTriangle(float* vertices, unsigned int dataSize);
private:
    unsigned int m_RendererID;
    unsigned int m_VertexBuffer, m_VertexArrayObject;

};
