//
//  VertexArrray.cpp
//  2DRayTracer
//
//  Created by Pari Patankar on 10/09/25.
//
#include "pch.h"
#include "VertexAttrib.h"

VertexArray::VertexArray(){
    glGenVertexArrays(1, &m_RendererID);
    
}

VertexArray::~VertexArray(){
    glDeleteVertexArrays(1, &m_RendererID);
}

void VertexArray::Bind() const{
    glBindVertexArray(m_RendererID);
}

void VertexArray::Unbind() const{
    glBindVertexArray(0);
}

void VertexArray::AddVertexBuffer(const VertexBuffer&, int index, int count, GLenum type, bool normalized, int stride, const void* offset){
    Bind();
    //vb.Bind();
    glEnableVertexAttribArray(index);
    glVertexAttribPointer(index, count, type, normalized, stride, offset);
}
