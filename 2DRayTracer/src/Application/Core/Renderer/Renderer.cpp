#include "pch.h"

#include "Renderer.h"

static bool s_GLFWInitialized = false;

Renderer::Renderer() {
	Init();
}

Renderer::~Renderer() {
	Shutdown();
}

void Renderer::Init() {

}

void Renderer::Shutdown() {
}
