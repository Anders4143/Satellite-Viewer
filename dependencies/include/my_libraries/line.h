#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <Eigen/Core>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <shader/shader.h>
#include <camera/camera.h>

class Line
{
public:
    Shader lineShader;
    int num_vertices;
    unsigned int VAO, VBO;
    glm::vec3 line_color;

    Line(std::vector<glm::vec3> vertices, glm::vec3 color);
    ~Line();

    void updateLine(std::vector<glm::vec3> new_line);

    void Draw(Camera& sceneCamera);
};