#pragma once

#include "Application/Agents/Primitives/TransformComponent.h"
#include "Application/Agents/Primitives/VisualComponent.h"



struct RenderCommand {
	TransformComponent& tc;
	VisualComponent& vc;
};

class RenderCommandBuffer {
public:
	RenderCommandBuffer();
	~RenderCommandBuffer();

	void Submit(RenderCommand& renderCommand);
	
	void SwapBuffers();

private:
	std::vector<RenderCommand> _Buffer1;
	std::vector<RenderCommand> _Buffer2;

	std::vector<RenderCommand>* m_ReadBuffer{ nullptr };
	std::vector<RenderCommand>* m_WriteBuffer{ nullptr };
};