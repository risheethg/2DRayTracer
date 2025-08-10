#include <pch.h>

#include "Application.h"

Application::Application() {
	Init();
}

Application::~Application() {
	Shutdown();
}

void Application::Init() {
	m_Renderer = std::make_unique<Renderer>();
}

void Application::Shutdown() {

}

void Application::Run() {
	while (m_Running) {
		m_Renderer->Clear();
		m_Renderer->Poll();
	}
}