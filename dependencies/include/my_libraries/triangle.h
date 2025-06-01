#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include <vector>

class Triangle
{
public: 
    float xPos, yPos, cntd_dist;
    unsigned int VAO, VBO;

    // constructor
    Triangle(float xPos, float yPos, float centroid_dist);
    // destructor
    ~Triangle();
    //draws the circle
    void Draw();
};