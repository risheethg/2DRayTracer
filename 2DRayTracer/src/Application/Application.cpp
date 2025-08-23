#include "pch.h"

#include "Application.h"

#define BIND_EVENT_FN(x) std::bind(&Application::x, this, std::placeholders::_1)

Application::Application() {
	Init();
}

Application::~Application() {
	Shutdown();
}

void Application::Init() {
	Log::Init();
	LOG_WARN("Initializing Application...");
	m_Window = std::make_unique<Window>();
	m_Window->SetEventCallback(BIND_EVENT_FN(OnEvent));
}

void Application::Shutdown() {

}

void Application::Run() {
	while (m_Running) {
		///////////////////////
		//// Temp OpenGL Commands
		glClearColor(0.5f, 0.7f, 0.5f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		///////////////////////
		for (Layer* layer : m_LayerStack)
			layer->OnUpdate();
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