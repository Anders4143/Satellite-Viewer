#include <my_libraries/model.h>

glm::mat4 Model::GetModelMatrix()
{  
    return m_model_matrix;
}

void Model::SetModelMatrix(glm::mat4 model)
{
    m_model_matrix = model;
}

Mesh Model::GetMesh()
{
    return m_mesh;
}

Model::Model()
{
    m_model_matrix = glm::mat4(1.0);
}