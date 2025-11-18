#include "pch.h"

#include "Application.h"

#include "Application/Core/Input.h"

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
	ASSERT_CORE(s_Application, "Application already exists!");
	Log::Init();
	LOG_CORE_WARN("Initializing Application...");
	m_Window = std::make_unique<Window>();
	m_Window->SetEventCallback(BIND_EVENT_FN(OnEvent));
	m_Scene = std::make_unique<Scene>();
	ImGuiLayer::Init();
  
    for (Layer* layer : m_LayerStack)
        layer->OnAttach();
}

void Application::Shutdown() {
	for (Layer* layer : m_LayerStack)
		layer->OnDetach();
  
	ImGuiLayer::Shutdown();
}

void Application::Run() {
	while (m_Running) {
		//Timestep (Delta Time) calculation
		float time = Window::GetGLFWTime();
		Timestep timestep = time - m_LastFrameTime;
		m_LastFrameTime = time;

		///////////////////////
		//// Temp OpenGL Commands
        float colorB = 0.0;
        if(Input::IsKeyPressed(GLFW_KEY_W)) {
            colorB = 1.0;
        }
		glClearColor(0.5f, 0.7f, colorB, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		///////////////////////
    
		m_Scene->OnUpdate(timestep);
		m_Scene->OnRender();

		for (Layer* layer : m_LayerStack)
			layer->OnUpdate(timestep);
    
		for (Layer* layer : m_LayerStack)
			ImGuiLayer::OnUpdate(layer, &Layer::OnImGuiRender);
    
		m_Window->OnUpdate();
	}
}

void Application::OnEvent(Event& event)
{
	LOG_CORE_TRACE("{0}", event.ToString());
	EventDispatcher eventDispatcher(event);
	eventDispatcher.Dispatch<WindowCloseEvent>(BIND_EVENT_FN(OnCloseEvent));
	for(std::vector<Layer*>::iterator it = m_LayerStack.begin(); it > m_LayerStack.begin(); it--) {
		(*it)->OnEvent(event);
		if (event.m_Handled)
			break;
	}
}

void Application::PushOverlay(Layer* overlay) {
	m_LayerStack.PushOverlay(overlay);
	overlay->OnAttach();
}

void Application::PushLayer(Layer* layer) {
	m_LayerStack.PushLayer(layer);
	layer->OnAttach();
}

bool Application::OnCloseEvent(WindowCloseEvent& event) {
	m_Running = false;
	return true;
}

bool Application::OnWindowResizeEvent(WindowResizeEvent& event) {
	GetWindow().SetWidth(event.GetWidth());
	GetWindow().SetHeight(event.GetHeight());
	return true;
}

