#include <pch.h>

#include "Renderer.h"

Renderer::Renderer() {
	Init();
}

Renderer::~Renderer() {
	Shutdown();
}

void Renderer::Init() {
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	
	m_Window = glfwCreateWindow(800, 600, "2D Ray Tracer", nullptr, nullptr);
	if (m_Window == nullptr) {
		std::cout << "Failed to initialize GLAD" << std::endl;
		glfwTerminate();
	}
	glfwMakeContextCurrent(m_Window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Failed to initialize GLAD" << std::endl;
		return;
	}
}

void Renderer::Shutdown() {
	glfwDestroyWindow(m_Window);
	glfwTerminate();
}

void Renderer::Clear() {
	glClearColor(0.5f, 1.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::Poll() {
	glfwPollEvents();
	glfwSwapBuffers(m_Window);
}