#pragma once

//  IndexBuffer.h
//  2DRayTracer
//
//  Created by Pari Patankar on 09/09/25.
//

class IndexBuffer{
private:
    unsigned int m_RendererID;
    unsigned int m_count;
public:
    IndexBuffer(const void* data, unsigned int count);
    ~IndexBuffer();
    
    void Bind() const;
    void Unbind() const;
    inline unsigned int GetCount() {
        return m_count;
    }
};
