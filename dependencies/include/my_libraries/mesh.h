#pragma once

#include <glad/glad.h>
#include <Eigen/Core>
#include <glm/glm.hpp>

typedef Eigen::Matrix<GLfloat, Eigen::Dynamic, 3, Eigen::RowMajor> List3df;
typedef Eigen::Matrix<GLint, Eigen::Dynamic, 3, Eigen::RowMajor> List3di;

class Mesh
{
    private:
        List3df m_vertices;
        List3di m_faces;
        GLuint m_VAO;
        GLuint m_VBO;
        GLuint m_EBO;

        void GenerateVAO();

    public:
        Mesh();

        Mesh(List3df vertices, List3di faces);

        List3df GetVertices();

        List3di GetFaces();

        GLuint GetNumEdges();

        GLuint GetVAO();

        void CleanUP();

};