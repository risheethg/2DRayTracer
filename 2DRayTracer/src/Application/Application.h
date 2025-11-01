#pragma once

#include "Core/Window/Window.h"
#include "Core/Layers/Layer.h"
#include "Core/Layers/ImGuiLayer/ImGuiLayer.h"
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
	inline static Application& GetApplication() { return *s_Application; }

<<<<<<< HEAD
	inline Window* GetWindow() { return m_Window.get(); }
=======
	inline static Application& GetApplication() { return *s_Application; }
	inline Window& GetWindow() { return *m_Window.get(); }
>>>>>>> main
	void Init();
	void Shutdown();

	void Run();
	void OnEvent(Event& event);
	void PushOverlay(Layer* overlay);
	void PushLayer(Layer* layer);

	bool OnCloseEvent(WindowCloseEvent& event);
	bool OnWindowResizeEvent(WindowResizeEvent& event);
private:
	LayerStack m_LayerStack;
	bool m_Running = true;
	std::unique_ptr<Window> m_Window;
	static Application* s_Application;
    std::unique_ptr<ImGuiLayer> m_ImGuiLayer;
};

