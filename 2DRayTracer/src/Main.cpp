#include "pch.h"

#include "Application/Application.h"


  ///////////////
 //Entry Point//
///////////////

int main() {
	Application* app = new Application();
	app->Run();
    delete app;
}
