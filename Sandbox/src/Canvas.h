#pragma once

#include "Engine.h"

///TEMP
float vertices[] = {
        -0.5f, -0.5f, 0.0f, // Bottom-left
         0.5f, -0.5f, 0.0f, // Bottom-right
         0.0f,  0.5f, 0.0f  // Top
};
///

class Canvas : public Layer 
{
public:

    Canvas()
        : Layer("Demo Canvas Layer")
    {
        m_CanvasRenderer = new Renderer();
    };
    ~Canvas() 
    {
        delete m_CanvasRenderer;
    };

    void OnUpdate() {
        //m_CanvasRenderer->DrawTriangle(vertices, sizeof(vertices));
        m_CanvasRenderer->DrawCircle(0.5f, 10);
    }
private:
    Renderer* m_CanvasRenderer;
};