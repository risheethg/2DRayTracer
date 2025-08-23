#pragma once

#include "Core/Window/Window.h"
#include "Core/Layers/Layer.h"
#include "Core/Layers/LayerStack.h"

class Application
{
public:
	Application();
	~Application();

	void Init();
	void Shutdown();

	void Run();
private:
	bool m_Running = true;

	std::unique_ptr<Window> m_Window;

	LayerStack m_LayerStack;
};
