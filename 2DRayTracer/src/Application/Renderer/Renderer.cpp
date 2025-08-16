#include "pch.h"

#include "Renderer.h"

Renderer::Renderer() {
	Init();
}

Renderer::~Renderer() {
	Shutdown();
}

void Renderer::Init() {
    if (!glfwInit()) {
        std::cout << "ERROR: Failed to initialize GLFW!" << std::endl;
        return; // Or handle error appropriately
    }

    // --- FIX #2: Request a modern OpenGL 3.3 Core Profile ---
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    #ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // Required on macOS
    #endif

    m_Window = glfwCreateWindow(800, 600, "2D Ray Tracer", nullptr, nullptr);
    if (m_Window == nullptr) {
        // --- FIX #1: Correct error message and properly terminate ---
        std::cout << "ERROR: Failed to create GLFW window!" << std::endl;
        glfwTerminate();
        return; // <-- IMPORTANT: Stop execution here
    }
    glfwMakeContextCurrent(m_Window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "ERROR: Failed to initialize GLAD!" << std::endl;
        // Clean up window since it was successfully created
        glfwDestroyWindow(m_Window);
        glfwTerminate();
        return;
    }

    std::cout << "Renderer initialized successfully." << std::endl;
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
