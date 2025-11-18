#pragma once

#include "Engine.h"

#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

///TEMP
static float vertices[] = {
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
        m_CameraController = new CameraController();
    };
    ~Canvas() 
    {
        delete m_CanvasRenderer;
        delete m_CameraController;
    };

    void OnUpdate(Timestep ts) override {
        m_CanvasRenderer->DrawCircle(0.5f, 10, m_CameraController->GetCamera());
        m_CanvasRenderer->DrawTriangle(vertices, sizeof(vertices), m_CameraController->GetCamera());
        m_CameraController->OnUpdate(ts);
    }
    
    void OnImGuiRender() override {     
        ImGui::Button("hello!");
    }
    
private:
    Renderer* m_CanvasRenderer;
    CameraController* m_CameraController;
};
