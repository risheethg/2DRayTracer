#pragma once

//
//  Input.h
//  2DRayTracer
//
//  Created by Pari Patankar on 29/10/25.
//

#include "Application/pch.h"
#include "Application/Application.h"

class Input {
public:
    static bool IsKeyPressed(unsigned int keyCode) {
        return s_Instance->IsKeyPressedImpl(keyCode);
    }
    
	static inline bool IsKeyReleased(unsigned int keyCode) {
		return s_Instance->IsKeyReleasedImpl(keyCode);
	}

	static inline bool IsMouseButtonPressed(unsigned int keyCode) {
		return s_Instance->IsMouseButtonPressedImpl(keyCode);
	}

	static inline bool IsMouseButtonReleased(unsigned int keyCode) {
		return s_Instance->IsMouseButtonReleasedImpl(keyCode);
	}

	static inline std::pair<int, int> GetCursorPos() {
		return s_Instance->GetCursorPosImpl();
	}

	static inline  int GetCursorXPos() {
		return s_Instance->GetCursorXPosImpl();
	}

	static inline int GetCursorYPos() {
		return s_Instance->GetCursorYPosImpl();
	}

private:
	inline bool IsKeyPressedImpl(unsigned int keyCode) {
		GLFWwindow* window = Application::GetApplication().GetWindow().GetGLFWWindow();
		return glfwGetKey(window, keyCode) == GLFW_PRESS || glfwGetKey(window, keyCode) == GLFW_REPEAT;
	}

	inline bool IsKeyReleasedImpl(unsigned int keyCode) {
		GLFWwindow* window = Application::GetApplication().GetWindow().GetGLFWWindow();
		return glfwGetKey(window, keyCode) == GLFW_RELEASE;
	}

	inline bool IsMouseButtonPressedImpl(unsigned int keyCode) {
		GLFWwindow* window = Application::GetApplication().GetWindow().GetGLFWWindow();
		return  glfwGetMouseButton(window, keyCode) == GLFW_PRESS;
	}

	inline bool IsMouseButtonReleasedImpl(unsigned int keyCode) {
		GLFWwindow* window = Application::GetApplication().GetWindow().GetGLFWWindow();
		return  glfwGetMouseButton(window, keyCode) == GLFW_RELEASE;
	}

	inline std::pair<int, int> GetCursorPosImpl() {
		GLFWwindow* window = Application::GetApplication().GetWindow().GetGLFWWindow();
		double x, y;
		glfwGetCursorPos(window, &x, &y);
		return { (int)x, (int)y };
	}

	inline  int GetCursorXPosImpl() {
		return GetCursorPosImpl().first;
	}

	inline int GetCursorYPosImpl() {
		return GetCursorPosImpl().second;
	}

private:
    static Input* s_Instance;
};
