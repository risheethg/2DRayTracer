#pragma once

#include "Application/Core/Events/Event.h"
#include "Application/Core/Events/MouseEvent.h"
#include "Application/Core/Events/KeyEvent.h"
#include "Application/Core/Events/ApplicationEvent.h"

struct WindowProperties {
	std::string Title;
	unsigned int Width;
	unsigned int Height;

	WindowProperties(const std::string& title = "Ray Tracer", unsigned int width = 1280, unsigned int height = 720)
		: Title(title), Width(width), Height(height)
	{
	}
};

class Window
{
public:
	Window(const WindowProperties& windowProps = WindowProperties());
	~Window();

	using EventCallbackFn = std::function<void(Event&)>;

	void OnUpdate();

	inline GLFWwindow* GetGLFWWindow() const { return m_Window; }

	inline unsigned int GetWidth() const { return m_Width; }
	inline unsigned int GetHeight() const { return m_Height; }
	inline void SetWidth(int width) { m_Width = (unsigned int)width; }
	inline void SetHeight(int height) { m_Height = (unsigned int)height; }

	inline void SetEventCallback(const EventCallbackFn& callback) { m_Data.EventCallback = callback; }

	static float GetGLFWTime() { return (float)glfwGetTime(); }

private:
	void Init(const WindowProperties& windowProps);
	void Shutdown();

private:
	unsigned int m_Height, m_Width;

	GLFWwindow* m_Window;

	struct WindowData {
		std::string Title;
		unsigned int Width, Height;
		bool Vsync;
		EventCallbackFn EventCallback;
	} m_Data;
};

