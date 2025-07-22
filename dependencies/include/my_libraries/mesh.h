#pragma once

#include <glad/glad.h>
#include <Eigen/Core>
#include <glm/glm.hpp>

typedef Eigen::Matrix<float, Eigen::Dynamic, 3, Eigen::RowMajor> List3df;
typedef Eigen::Matrix<int, Eigen::Dynamic, 3, Eigen::RowMajor> List3di;

typedef Eigen::Matrix<float, Eigen::Dynamic, 8, Eigen::RowMajor> List8df;

class Mesh
{
    private:
        List8df m_vertices;
        List3di m_faces;
        unsigned int m_VAO;
        unsigned int m_VBO;
        unsigned int m_EBO;

        void GenerateVAO();

    public:
        Mesh();

        Mesh(List8df vertices, List3di faces);

        List8df GetVertices();

        List3di GetFaces();

        unsigned int GetNumEdges();

        unsigned int GetVAO();

        void CleanUP();

};