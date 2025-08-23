#include "pch.h"

#include "Application.h"

Application::Application() {
	Init();
}

Application::~Application() {
	Shutdown();
}

void Application::Init() {
	Log::Init();
	LOG_INFO("Initializing Application...");
	m_Window = std::make_unique<Window>();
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
