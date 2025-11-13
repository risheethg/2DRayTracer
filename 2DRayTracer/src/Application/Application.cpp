#include "pch.h"

#include "Application.h"
#include "Application/Core/Layers/ImGuiLayer/ImGuiLayer.h"

#define BIND_EVENT_FN(x) std::bind(&Application::x, this, std::placeholders::_1)

Application* Application::s_Application = nullptr;

Application::Application() {
	Init();
}

Application::~Application() {
	Shutdown();
}

void Application::Init() {
	s_Application = this;
	ASSERT(s_Application, "Application already exists!");
	Log::Init();
	LOG_WARN("Initializing Application...");
	m_Window = std::make_unique<Window>();
	m_Window->SetEventCallback(BIND_EVENT_FN(OnEvent));
<<<<<<< Updated upstream

	//ImGuiLayer
	m_LayerStack.PushOverlay(new ImGuiLayer("ImGuiLayer"));
	for (Layer* layer : m_LayerStack)
		layer->OnAttach();
=======
 
	ImGuiLayer::Init();

    for (Layer* layer : m_LayerStack)
        layer->OnAttach();
>>>>>>> Stashed changes
}

void Application::Shutdown() {
	for (Layer* layer : m_LayerStack)
		layer->OnDetach();
<<<<<<< Updated upstream
=======
	ImGuiLayer::Shutdown();
>>>>>>> Stashed changes
}

void Application::Run() {
	while (m_Running) {
		///////////////////////
		//// Temp OpenGL Commands
		glClearColor(0.5f, 0.7f, 0.5f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		///////////////////////
<<<<<<< Updated upstream
		for (Layer* layer : m_LayerStack)
			layer->OnUpdate();
=======

        for (Layer* layer : m_LayerStack)
			layer->OnUpdate();

		for (Layer* layer : m_LayerStack)
			ImGuiLayer::OnUpdate(layer, &Layer::OnImGuiRender);
        
>>>>>>> Stashed changes
		m_Window->OnUpdate();
	}
}

void Application::OnEvent(Event& event)
{
	LOG_TRACE("{0}", event.ToString());
	EventDispatcher eventDispatcher(event);
	eventDispatcher.Dispatch<WindowCloseEvent>(BIND_EVENT_FN(OnCloseEvent));
	for(std::vector<Layer*>::iterator it = m_LayerStack.begin(); it > m_LayerStack.begin(); it--) {
		(*it)->OnEvent(event);
		if (event.m_Handled)
			break;
	}
}

bool Application::OnCloseEvent(WindowCloseEvent& event) {
	m_Running = false;
	return true;
}

bool Application::OnWindowResizeEvent(WindowResizeEvent& event) {
	GetWindow()->SetWidth(event.GetWidth());
	GetWindow()->SetHeight(event.GetHeight());
	return true;
}