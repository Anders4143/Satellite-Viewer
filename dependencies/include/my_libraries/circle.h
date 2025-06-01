#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include <vector>

class Circle
{
public: 
    float xPos, yPos, radius;
    int steps;
    unsigned int VAO, VBO;

    // constructor
    Circle(float xPos, float yPos, float radius, int steps);
    // destructor
    ~Circle();
    //draws the circle
    void Draw();
};