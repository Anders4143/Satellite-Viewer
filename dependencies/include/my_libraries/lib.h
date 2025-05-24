#pragma once

#include <glad/glad.h> //glad must go before glfw
#include <GLFW/glfw3.h>


//frame buffer call back function prototype
void framebuffer_size_callback(GLFWwindow* window, int width, int height);

//processInput prototype
void processInput(GLFWwindow *window);

