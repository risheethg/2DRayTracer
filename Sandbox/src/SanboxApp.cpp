#include "Engine.h"
#include "Canvas.h"

class Sandbox : public Application {
public:
	Sandbox() {
		LOG_INFO("Sandbox Created!");
		PushLayer(new Canvas());
	}

	~Sandbox() {

	}
};

Application* CreateApplication() {
	return new Sandbox();
}

