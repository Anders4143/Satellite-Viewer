#pragma once

#include <my_libraries/mesh.h>
//#include <Eigen/Core>
#include <glm/glm.hpp>

class Model
{
    public:
        glm::mat4 GetModelMatrix();

        void SetModelMatrix(glm::mat4 model);

        Mesh GetMesh();

    protected:
        Mesh m_mesh;

        glm::mat4 m_model_matrix;

        Model();
};