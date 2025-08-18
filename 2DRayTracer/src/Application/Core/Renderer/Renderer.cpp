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
    if (!s_GLFWInitialized) {
        int success = glfwInit();
        ASSERT(success, "Failed to initialize GLLFW!");
        s_GLFWInitialized = true;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    #ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); 
    #endif

    m_Window = glfwCreateWindow(800, 600, "2D Ray Tracer", nullptr, nullptr);
    glfwMakeContextCurrent(m_Window);
    
    int status = gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
    ASSERT(status, "Failed to initialize GLAD!");

    LOG_INFO("Renderer Initialized Successfuly!");
}

void Renderer::Shutdown() {
	glfwDestroyWindow(m_Window);
	glfwTerminate();
}

void Renderer::Clear() {
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::Poll() {
	glfwPollEvents();
	glfwSwapBuffers(m_Window);
}

bool Renderer::ShouldClose() const{
    return glfwWindowShouldClose(m_Window);
}
