#include "Engine.h"

#include "ImGUIDemo.h"
#include "Canvas.h"

class Sandbox : public Application {
public:
	Sandbox() {
		LOG_INFO("Sandbox Created!");
		PushOverlay(new ImGUIDemo());
		PushLayer(new Canvas());
	}

	~Sandbox() {

	}
};

Application* CreateApplication() {
	return new Sandbox();
}

