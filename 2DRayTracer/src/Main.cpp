#include "pch.h"

#include "Application/Application.h"


  ///////////////
 //Entry Point//
///////////////

int main() {
	Application* app = new Application();
    Application App;
	app->Run();
	delete app;
    App.Run();
}
