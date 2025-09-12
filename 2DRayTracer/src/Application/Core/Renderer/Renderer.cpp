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

    glGenBuffers(1, &vbo); LOG_INFO("Generated VBO: {0}", vbo);
    glGenVertexArrays(1, &vao); LOG_INFO("Generated VAO: {0}", vao);

    // Make sure your Shader constructor actually works and logs errors
    Shader shader("./Users/paripatankar/Documents/2DRayTracer2/2DRayTracer/res/shaders/shader.glsl"); // Assuming this constructor loads, compiles, links, and has error checking

    LOG_INFO("Shader program ID: {0}", shader.GetRendererID()); // Add a GetProgramID() method to your Shader class

    glBindVertexArray(vao); LOG_INFO("Bound VAO: {0}", vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo); LOG_INFO("Bound VBO: {0}", vbo);
    glBufferData(GL_ARRAY_BUFFER, dataSize, vertices, GL_STATIC_DRAW); LOG_INFO("Buffer Data sent.");

    glVertexAttribPointer(0, 3, GL_FLOAT, false, 3 * sizeof(float), (void*)0); LOG_INFO("glVertexAttribPointer set.");
    glEnableVertexAttribArray(0); LOG_INFO("VertexAttribArray enabled.");

    shader.Bind(); LOG_INFO("Shader bound.");
    glDrawArrays(GL_TRIANGLES, 0, 3); LOG_INFO("glDrawArrays called.");
    shader.Unbind(); LOG_INFO("Shader unbound.");

    glBindVertexArray(0); LOG_INFO("VAO unbound.");

    glDeleteBuffers(1, &vbo); LOG_INFO("VBO deleted.");
    glDeleteVertexArrays(1, &vao); LOG_INFO("VAO deleted.");
}
