#pragma once

#include "../Layer.h"

class RT_API ImGuiLayer : public Layer
{
public:
	ImGuiLayer(const std::string& name);
	~ImGuiLayer();

	void OnAttach();
	void OnDetach();
	void OnUpdate();
	void OnEvent(Event& event) override;
private:
};

