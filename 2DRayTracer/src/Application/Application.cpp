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
	m_Renderer = std::make_unique<Renderer>();
	LOG_INFO("Application Initialized Successfuly!");
}

void Application::Shutdown() {

}

void Application::Run() {
	while (m_Running) {
        if (m_Renderer->ShouldClose()) {
			m_Running = false;
			break;
        }
		m_Renderer->Clear();
		m_Renderer->Poll();
	}
}
