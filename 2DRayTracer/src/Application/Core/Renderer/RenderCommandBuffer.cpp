#include <pch.h>

#include "RenderCommandBuffer.h"

RenderCommandBuffer::RenderCommandBuffer() {
	m_ReadBuffer = &_Buffer1;
	m_WriteBuffer = &_Buffer2;
}

RenderCommandBuffer::~RenderCommandBuffer() = default;

void RenderCommandBuffer::Submit(RenderCommand& renderCommand) {
	if (m_WriteBuffer) {
		m_WriteBuffer->push_back(renderCommand);
	}
}

void RenderCommandBuffer::SwapBuffers() {
	std::swap(m_ReadBuffer, m_WriteBuffer);
	if (m_WriteBuffer) {
		m_WriteBuffer->clear();
	}
}