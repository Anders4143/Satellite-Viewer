#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <shader/shader.h>
#include <shader/shader.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Arrow
{
public:
    Shader shader;
    int length;
    unsigned int VAO, VBO;
    glm::vec3 position;
    glm::vec3 direction; 

    Arrow(int length, glm::vec3 position, glm::vec3 direction);

    ~Arrow();

    void Draw( glm::mat4 view, glm::mat4 projection);

    void position_update(glm::vec3 position);

    void direction_update(glm::vec3 direction);

//private: 
    //float *scale_vertices( );
};