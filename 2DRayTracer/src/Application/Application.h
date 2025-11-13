#pragma once

#include "Core/Window/Window.h"
#include "Core/Layers/Layer.h"
<<<<<<< Updated upstream
=======
#include "Core/Layers/ImGui/ImGuiLayer.h"
>>>>>>> Stashed changes
#include "Core/Layers/LayerStack.h"
#include "Core/Events/Event.h"
#include "Core/Events/ApplicationEvent.h"
#include "Core/Events/MouseEvent.h"

<<<<<<< Updated upstream
class Application
=======

class  Application
>>>>>>> Stashed changes
{
public:
	Application();
	~Application();

	inline static Application* GetApplication() { return s_Application; }
	inline Window* GetWindow() { return m_Window.get(); }
	void Init();
	void Shutdown();

	void Run();
	void OnEvent(Event& event);

	bool OnCloseEvent(WindowCloseEvent& event);
	bool OnWindowResizeEvent(WindowResizeEvent& event);
private:
	bool m_Running = true;
<<<<<<< Updated upstream
=======
	std::unique_ptr<Window> m_Window;
	static Application* s_Application;
};
>>>>>>> Stashed changes

	std::unique_ptr<Window> m_Window;

	LayerStack m_LayerStack;

	static Application* s_Application;
};
