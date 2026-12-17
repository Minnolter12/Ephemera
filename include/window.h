#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

void closeWindow(
    GLFWwindow* window, int key,
    int scancode, int action, int mode
);

GLFWwindow* create_window(
    int width, 
    int height, 
    const char* title
);
