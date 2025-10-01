#pragma once

#include "Core/Defines.h"

#include "Core/Window/Window.h"
#include "Core/Layers/Layer.h"
#include "Core/Layers/LayerStack.h"
#include "Core/Events/Event.h"
#include "Core/Events/ApplicationEvent.h"
#include "Core/Events/MouseEvent.h"
#include "Core/Renderer/Renderer.h"

class RT_API Application
{
public:
	Application();
	virtual ~Application();

	inline static Application* GetApplication() { return s_Application; }
	inline Window* GetWindow() { return m_Window.get(); }
	void Init();
	void Shutdown();

	void Run();
	void OnEvent(Event& event);

	bool OnCloseEvent(WindowCloseEvent& event);
	bool OnWindowResizeEvent(WindowResizeEvent& event);
    
    Renderer m_Renderer;
private:
	bool m_Running = true;

	std::unique_ptr<Window> m_Window;

	LayerStack m_LayerStack;

	static Application* s_Application;
};
