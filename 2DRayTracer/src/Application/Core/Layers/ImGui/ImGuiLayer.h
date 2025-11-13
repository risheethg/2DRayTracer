#pragma once

#include "../Layer.h"

class ImGuiLayer {
public:
	ImGuiLayer();
	~ImGuiLayer();

	static void Init();
	static void Shutdown();

	static void OnUpdate(Layer* layer, void(Layer::*OnImGuiRender)());

private:
	static ImGuiLayer* s_Instance;
};

