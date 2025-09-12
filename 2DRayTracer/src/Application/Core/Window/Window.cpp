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
	LOG_INFO("Creating a window with properties : {0} {1} {2}", windowProps.Width, windowProps.Height, windowProps.Title);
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
	glfwSetWindowUserPointer(m_Window, &m_Data);

	int status = gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
	ASSERT(status, "Failed to initialize GLAD!");
    LOG_INFO("OpenGL Vendor: {0}", (const char*)glGetString(GL_VENDOR));
    LOG_INFO("OpenGL Renderer: {0}", (const char*)glGetString(GL_RENDERER));
    LOG_INFO("OpenGL Version String: {0}", (const char*)glGetString(GL_VERSION));
    LOG_INFO("GLSL Version String: {0}", (const char*)glGetString(GL_SHADING_LANGUAGE_VERSION));
	LOG_INFO("Window Created Successfuly!");

	glfwSetWindowCloseCallback(m_Window, [](GLFWwindow* window) {
			WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
			WindowCloseEvent e;
			data.EventCallback(e);
	});

	glfwSetCursorPosCallback(m_Window, [](GLFWwindow* window, double xPos, double yPos) {
			WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
			MouseMovedEvent e((int)xPos, (int)yPos);
			data.EventCallback(e);
	});

	glfwSetMouseButtonCallback(m_Window, [](GLFWwindow* window, int button, int action, int mods) {
			WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
			switch (action) {
			case GLFW_PRESS: 
				{
					MouseButtonPressedEvent e(button);
					data.EventCallback(e);
					break;
				}
			case GLFW_RELEASE: 
				{
					MouseButtonReleasedEvent e(button);
					data.EventCallback(e);
					break;
				}
			}
	});

	glfwSetScrollCallback(m_Window, [](GLFWwindow* window, double xoffset, double yoffset) {
		WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
		MouseScrolledEvent e(xoffset, yoffset);
		data.EventCallback(e);
	});

	glfwSetWindowSizeCallback(m_Window, [](GLFWwindow* window, int width, int height) {
		WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
		WindowResizeEvent e(width, height);
		data.EventCallback(e);
	});
}

void Window::Shutdown() {
	glfwDestroyWindow(m_Window);
	glfwTerminate();
}

void Window::OnUpdate() {
	glfwPollEvents();
	glfwSwapBuffers(m_Window);
}
