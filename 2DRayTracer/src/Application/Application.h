#pragma once

#include "Core/Window/Window.h"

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
};
