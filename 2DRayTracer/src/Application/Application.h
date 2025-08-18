#pragma once

#include "Core/Renderer/Renderer.h"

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

	std::unique_ptr<Renderer> m_Renderer;
};
