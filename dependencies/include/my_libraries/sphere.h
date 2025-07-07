#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <shader/shader.h>
#include <shader/shader.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Sphere
{
public:
    Shader shader;
    glm::vec3 position;
    unsigned int VAO, VBO, EBO;
    float radius;
    int latitude;
    int longitude;

    Sphere(float radius, int latitude, int longitude);

    ~Sphere();

    void Draw(glm::mat4 view, glm::mat4 projection);

    void position_update(glm::vec3 position);
};