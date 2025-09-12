#pragma once
//  VertexBuffer.h
//  2DRayTracer
//
//  Created by Pari Patankar on 09/09/25.
//
class VertexBuffer {
private:
    unsigned int m_RendererID;
public:
    VertexBuffer(const void* data, unsigned int size);
    ~VertexBuffer();
    
    void Bind() const;
    void Unbind() const;
};
