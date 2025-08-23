#pragma once

#include "Core/Window/Window.h"
#include "Core/Layers/Layer.h"
#include "Core/Layers/LayerStack.h"
#include "Core/Events/Event.h"
#include "Core/Events/ApplicationEvent.h"
#include "Core/Events/MouseEvent.h"

class Application
{
public:
	Application();
	~Application();

	void Init();
	void Shutdown();

	void Run();
	void OnEvent(Event& event);

	bool OnCloseEvent(WindowCloseEvent& event);
private:
	bool m_Running = true;

	std::unique_ptr<Window> m_Window;

	LayerStack m_LayerStack;
};
