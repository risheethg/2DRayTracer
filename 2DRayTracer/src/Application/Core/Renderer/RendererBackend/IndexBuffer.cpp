//
//  IndexBuffer.cpp
//  2DRayTracer
//
//  Created by Pari Patankar on 09/09/25.
//
#include "pch.h"
#include "IndexBuffer.h"

IndexBuffer::IndexBuffer(const void* data, unsigned int count) : m_count(count) {
    glGenBuffers(1, &m_RendererID); //used to create unique names
    glBindBuffer(GL_ARRAY_BUFFER, m_RendererID); // binds the array buffer for the rendrerID
    glBufferData(GL_ARRAY_BUFFER, count*sizeof(GLuint), data, GL_STATIC_DRAW);//stores the buffer data (size, data, static is used so that we dont create a dynamic object
}
IndexBuffer::~IndexBuffer(){
    glDeleteBuffers(1, &m_RendererID);
}
void IndexBuffer::Bind() const {
    glBindBuffer(GL_ARRAY_BUFFER, m_RendererID);
}
void IndexBuffer::Unbind() const{
    glBindBuffer(GL_ARRAY_BUFFER,0);
}
