#pragma once
//  VertexAttrib.h
//  2DRayTracer
//
//  Created by Pari Patankar on 10/09/25.
//
#include "VertexBuffer.h"

class VertexArray{
private:
    unsigned int m_RendererID;
public:
    VertexArray();
    ~VertexArray();
    
    void Bind() const;
    void Unbind() const;
    
    void AddVertexBuffer(const VertexBuffer&, int index, int count, GLenum type, bool normalized, int stride, const void* offset);
};
