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
		m_Window->OnUpdate();
	}
}
