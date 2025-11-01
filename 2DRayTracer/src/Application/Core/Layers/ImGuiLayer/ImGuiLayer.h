#pragma once

#include "../Layer.h"

class RT_API ImGuiLayer : public Layer
{
public:
	ImGuiLayer(const std::string& name = "ImGui Renderer");
	~ImGuiLayer();

	void OnAttach() override;
	void OnDetach() override;
	void OnUpdate() override;
    
	void OnEvent(Event& event) override;
private:
};

