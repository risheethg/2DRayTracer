#pragma once

//
//  Input.h
//  2DRayTracer
//
//  Created by Pari Patankar on 29/10/25.
//

#include "pch.h"
#include "Application.h"


class Input {
public:
    static bool IsButtonPressed(unsigned int keyCode) {
        return s_Instance->IsButtonRenderImpl(keyCode);
    }
    
private:
    bool IsButtonRenderImpl(unsigned int keyCode) {
        GLFWwindow* window = Application::GetApplication().GetWindow().GetGLFWWindow();
        return glfwGetKey(window, keyCode) == GLFW_PRESS || glfwGetKey(window, keyCode) == GLFW_REPEAT;
    }
    
private:
    static Input* s_Instance;
};
