#include "pch.h"

#include "Renderer.h"

static bool s_GLFWInitialized = false;

Renderer::Renderer() {
	Init();
}

Renderer::~Renderer() {
	Shutdown();
}

void Renderer::Init() {

}

void Renderer::Shutdown() {
}


void Renderer::DrawTriangle(float* vertices, unsigned int dataSize) {
    unsigned int vbo, vao;

    glGenBuffers(1, &vbo);
    glGenVertexArrays(1, &vao); 

#if defined(_MSC_VER)
    Shader shader("C:/Dev/2DRayTracer/2DRayTracer/res/shaders/shader.glsl");
#elif defined(__APPLE__)
    /// POPO! Change it to what it is on your laptop 
    Shader shader("/Users/paripatankar/Desktop/2DRayTracer/2DRayTracer/res/shaders/shader.glsl");
#endif
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, dataSize, vertices, GL_STATIC_DRAW); 

    glVertexAttribPointer(0, 3, GL_FLOAT, false, 3 * sizeof(float), (void*)0); 
    glEnableVertexAttribArray(0);

    shader.Bind(); 
    glDrawArrays(GL_TRIANGLES, 0, 3); 
    shader.Unbind(); 

    glBindVertexArray(0); 

    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao); 
}
