#pragma once

#include "Engine.h"

#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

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
        m_CanvasRenderer->DrawTriangle(vertices, sizeof(vertices));
    }
    
    void OnImGuiRender() override {
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        ImGui::ShowDemoWindow();
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    }
    
private:
    Renderer* m_CanvasRenderer;
};
