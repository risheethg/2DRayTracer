#include "pch.h"
#include "ImGuiLayer.h"

#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

#include "Application/Application.h"

ImGuiLayer::ImGuiLayer(const std::string& name)
	: Layer(name)
{
}

ImGuiLayer::~ImGuiLayer()
{
}

void ImGuiLayer::OnAttach()
{
	// Setup Dear ImGui context
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls
	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;         // IF using Docking Branch

	// Setup Platform/Renderer backends
<<<<<<< HEAD
	ImGui_ImplGlfw_InitForOpenGL(Application::GetApplication().GetWindow()->GetGLFWWindow(), true);          // Second param install_callback=true will install GLFW callbacks and chain to existing ones.
=======
	ImGui_ImplGlfw_InitForOpenGL(Application::GetApplication().GetWindow().GetGLFWWindow(), true);          // Second param install_callback=true will install GLFW callbacks and chain to existing ones.
>>>>>>> main
	ImGui_ImplOpenGL3_Init();
}

void ImGuiLayer::OnDetach()
{
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
}

void ImGuiLayer::OnUpdate()
{
	// Start the Dear ImGui frame
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();
    OnImGuiRender();
	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void ImGuiLayer::OnEvent(Event& event)
{
	/// PIPOPIPO this is where you do event stuff.
}
