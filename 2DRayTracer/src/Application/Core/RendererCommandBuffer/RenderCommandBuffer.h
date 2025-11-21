#pragma once

#include "Application/Core/Renderer/RendererBackend/Texture.h"

struct DrawCommand {
	
	Texture& Texture;
	glm::mat4 ModelMatrix;
};

class RenderCommandBuffer
{
public:
	void Init();
	void Shutdown();

	void SubmitCommand();
private:
	void SwapBuffers();
	void Flush();

private:
	std::vector<DrawCommand> m_PBuffer;
	std::vector<DrawCommand> m_SBuffer;
	std::vector<DrawCommand>* m_ReadBuffer, m_WriteBuffer;

	static RenderCommandBuffer* s_Instance;
};

