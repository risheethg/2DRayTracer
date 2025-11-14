#include "pch.h"

#include "Renderer.h"

#include "Application/Application.h"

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


void Renderer::DrawTriangle(float* vertices, unsigned int dataSize, const Camera& camera) {
    float width = (float)Application::GetApplication().GetWindow().GetWidth();
    float height = (float)Application::GetApplication().GetWindow().GetHeight();

    m_ProjectionMatrix = glm::ortho(0.0f, width, 0.0f, height, -1.0f, 100.0f);
    m_ModelMatrix = glm::mat4(1.0f); // Temp
    m_ModelMatrix = glm::translate(m_ModelMatrix, glm::vec3(width / 2.0f, height / 2.0f, 0.0f));
    m_ModelMatrix = glm::scale(m_ModelMatrix, glm::vec3(200.0f, 200.0f, 1.0f));


    glGenBuffers(1, &m_VertexBuffer);
    glGenVertexArrays(1, &m_VertexArrayObject); 

#if defined(_MSC_VER)
    Shader shader("C:/Dev/2DRayTracer/2DRayTracer/res/shaders/shader.glsl");
#elif defined(__APPLE__)
    /// POPO! Change it to what it is on your laptop 
    Shader shader("/Users/paripatankar/Desktop/2DRayTracer/2DRayTracer/res/shaders/shader.glsl");
#endif
    glBindVertexArray(m_VertexArrayObject);
    glBindBuffer(GL_ARRAY_BUFFER, m_VertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, dataSize, vertices, GL_STATIC_DRAW); 

    glVertexAttribPointer(0, 3, GL_FLOAT, false, 3 * sizeof(float), (void*)0); 
    glEnableVertexAttribArray(0);

    shader.Bind(); 
    shader.SetMat4("u_Projection", m_ProjectionMatrix);
    glm::mat4 viewmat = camera.GetViewMatrix();
    shader.SetMat4("u_View", viewmat);
    shader.SetMat4("u_Model", m_ModelMatrix);
    glDrawArrays(GL_TRIANGLES, 0, 3); 
    shader.Unbind(); 

    glBindVertexArray(0); 

    glDeleteBuffers(1, &m_VertexBuffer);
    glDeleteVertexArrays(1, &m_VertexArrayObject);
}

void Renderer::DrawCircle(float radius, unsigned int num_of_segments, const Camera& camera) {
    float width = (float)Application::GetApplication().GetWindow().GetWidth();
    float height = (float)Application::GetApplication().GetWindow().GetHeight();

    m_ProjectionMatrix = glm::ortho(0.0f, width, 0.0f, height, -1.0f, 100.0f);
    m_ModelMatrix = glm::mat4(1.0f); // Temp
    m_ModelMatrix = glm::translate(m_ModelMatrix, glm::vec3(width / 2.0f, height / 2.0f, 0.0f));
    m_ModelMatrix = glm::scale(m_ModelMatrix, glm::vec3(200.0f, 200.0f, 1.0f));

    glm::fvec2 center = glm::fvec2(0.0f, 0.0f); //temp center
    
    std::vector<float> vertices;
    vertices.push_back(center.x);
    vertices.push_back(center.y);
    vertices.push_back(0.0f); //temp Z-coordinate
    
    for (int i = 0; i <= num_of_segments; i++) {
        float theta = 2.0f * 3.14f * float(i) / float(num_of_segments);
        float x = radius * glm::cos(theta);
        float y = radius * glm::sin(theta);

        vertices.push_back(x + center.x);
        vertices.push_back(y + center.y);
        vertices.push_back(0.0f);
    }

    Shader shader("C:/Dev/2DRayTracer/2DRayTracer/res/shaders/circle.glsl");

    glGenVertexArrays(1, &m_VertexArrayObject);
    glGenBuffers(1, &m_VertexBuffer);

    glBindVertexArray(m_VertexArrayObject);

    glBindBuffer(GL_ARRAY_BUFFER, m_VertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    shader.Bind();
    shader.SetMat4("u_Projection", m_ProjectionMatrix);
    glm::mat4 viewmat = camera.GetViewMatrix();
    shader.SetMat4("u_View", viewmat);
    shader.SetMat4("u_Model", m_ModelMatrix);
    glDrawArrays(GL_TRIANGLE_FAN, 0, num_of_segments + 2);
    shader.Unbind();

    glBindVertexArray(0);

    glDeleteBuffers(1, &m_VertexBuffer);
    glDeleteVertexArrays(1, &m_VertexArrayObject);
}
