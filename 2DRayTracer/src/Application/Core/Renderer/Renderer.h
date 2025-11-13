#pragma once

<<<<<<< Updated upstream
class Renderer
=======
#include "glm/glm.hpp"

#include "RendererBackend/VertexBuffer.h"
#include "RendererBackend/IndexBuffer.h"
#include "RendererBackend/VertexArray.h"
#include "Shaders/Shader.h"


class  Renderer
>>>>>>> Stashed changes
{
public:
	Renderer();
	~Renderer();

	void Init();
	void Shutdown();
private:
	unsigned int m_VertexBuffer;
	
};
