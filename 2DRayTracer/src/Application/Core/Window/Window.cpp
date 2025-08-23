#include "pch.h"
#include "Window.h"

static bool s_GLFWInitialized = false;

Window::Window(const WindowProperties& windowProps) {
	Init(windowProps);
}

Window::~Window() {
	Shutdown();
}

void Window::Init(const WindowProperties& windowProps) {
	LOG_INFO("Creating a window...");
	m_Data.Title = windowProps.Title;
	m_Data.Width = windowProps.Width;
	m_Data.Height = windowProps.Height;

	if (!s_GLFWInitialized) {
		int success = glfwInit();
		ASSERT(success, "Failed to initialize GLFW");
		s_GLFWInitialized = true;
	}
	
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	#ifdef __APPLE__
		glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	#endif

	m_Window = glfwCreateWindow(m_Data.Width, m_Data.Height, m_Data.Title.c_str(), nullptr, nullptr);
	glfwMakeContextCurrent(m_Window);

	int status = gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
	ASSERT(status, "Failed to initialize GLAD!");

	LOG_INFO("Window Created Successfuly!");
}

void Window::Shutdown() {
	glfwDestroyWindow(m_Window);
}

void Window::OnUpdate() {
	///////////////////////
	//// Temp OpenGL Commands
	glClearColor(0.5f, 0.7f, 0.5f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);
	///////////////////////
	glfwPollEvents();
	glfwSwapBuffers(m_Window);
}