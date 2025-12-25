#include "pch.h"
#include "RenderCommandBuffer.h"

RenderCommandBuffer* RenderCommandBuffer::s_Instance = nullptr;

	s_Instance = this;
void RenderCommandBuffer::Init() {
	s_Instance->m_WriteBuffer = &m_BufferA;
	s_Instance->m_ReadBuffer = &m_BufferB;
}

void RenderCommandBuffer::Shutdown() {
	s_Instance->m_BufferA->clear();
	s_Instance->m_BufferB->clear();

	s_Instance->m_WriteBuffer = nullptr;
	s_Instance->m_ReadBuffer = nullptr;
}

void RenderCommandBuffer::SubmitCommand(RenderCommand& renderCommand) {
	s_Instance->m_WriteBuffer->push_back(renderCommand);
}

void RenderCommandBuffer::SwapBuffers() {
	std::swap(m_ReadBuffer, m_WriteBuffer);
}

void RenderCommandBuffer::Flush()
{
	s_Instance->m_PBuffer->clear();
	s_Instance->m_SBuffer->clear();
}

void RenderCommandBuffer::FlushReadBuffer()
{
	s_Instance->m_ReadBuffer->clear();
}

void RenderCommandBuffer::FlushWriteBuffer()
{
	s_Instance->m_WriteBuffer->clear();
}


