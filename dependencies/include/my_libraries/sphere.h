#pragma once
#include <glad/glad.h>
#include <my_libraries/model.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


//A sphere is defied by a center and a radius
class Sphere : public Model
{
    private:
        GLfloat m_radius;
        glm::vec3 m_center;

        void UVSphereMesh(const GLfloat radius, const GLuint numU, const GLuint numv, Mesh &mesh);

    public:

        Sphere();

        Sphere(GLfloat radius, glm::vec3 position);
};