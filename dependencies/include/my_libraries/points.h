#pragma once
#include <glad/glad.h>
#include <shader/shader.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <camera/camera.h>

#include <cmath>
#include <iostream>

struct PointInstance {
    glm::vec3 pos;   // Center of the point
    float size;      // Size of the point (scale factor)
};


class Points
{
public:
    Shader pointShader;
    unsigned int VAO, quadVBO, instancesVBO;
    glm::vec3 pointColor;
    int num_instances;
    
    
    Points(std::vector<PointInstance> instances, glm::vec3 color);
    Points(PointInstance instance, glm::vec3 color);
    ~Points();

    void setColor(glm::vec3 color);
    void Draw(Camera *myCamera);

};

