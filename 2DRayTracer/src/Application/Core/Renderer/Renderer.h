#pragma once

#include "glm/glm.hpp"

#include "Application/Core/Camera.h"

#include "RendererBackend/VertexBuffer.h"
#include "RendererBackend/IndexBuffer.h"
#include "RendererBackend/VertexArray.h"
#include "RendererBackend/Shader.h"

class  Renderer
{
public:
	Renderer();
	~Renderer();

	void Init();
	void Shutdown();
	void DrawTriangle(float* vertices, unsigned int dataSize, const Camera& camera); //Temporary
	void DrawCircle(float radius, unsigned int num_of_segments, const Camera& camera); //Temporary
	void DrawQuad();
private:
    unsigned int m_RendererID;
    unsigned int m_VertexBuffer, m_VertexArrayObject, m_IndexBuffer;
	glm::mat4 m_ProjectionMatrix, /*Temporary*/ m_ModelMatrix;
};
