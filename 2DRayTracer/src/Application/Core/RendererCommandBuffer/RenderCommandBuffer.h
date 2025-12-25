#pragma once

#include "Application/Core/Renderer/RenderCommand.h"

class RenderCommandBuffer
{
public:
	 RenderCommandBuffer();
	 ~RenderCommandBuffer();

	static void Init();
	static void Shutdown();

	static void SubmitCommand(RenderCommand& renderCommand);
private:
	static void SwapBuffers();
	static void Flush();
	static void FlushReadBuffer();
	static void FlushWriteBuffer();
private:
	static std::vector<RenderCommand> m_BufferA, m_BufferB, *m_ReadBuffer, *m_WriteBuffer;
	static RenderCommandBuffer* s_Instance;
};

