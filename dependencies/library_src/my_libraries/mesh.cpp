#include <my_libraries/mesh.h>
#include <vector>


Mesh::Mesh(){};

Mesh::Mesh(List8df vertices, List3di faces)
{
    m_vertices = vertices;
    m_faces = faces;
    GenerateVAO();
}

List8df Mesh::GetVertices()
{
    return m_vertices;
}

List3di Mesh::GetFaces()
{
    return m_faces;
}

unsigned int Mesh::GetNumEdges()
{
    return 3*m_faces.rows();
}

unsigned int Mesh::GetVAO()
{
    return m_VAO;
}

void Mesh::GenerateVAO()
{
    glGenVertexArrays(1,&m_VAO);
 
    glGenBuffers(1,&m_VBO);

    glGenBuffers(1,&m_EBO);

    glBindVertexArray(m_VAO);

    // Heap buffers instead of variable-length arrays: VLAs are a Clang/GCC
    // extension that MSVC rejects (and large meshes could overflow the stack).
    std::vector<float> vertices(8 * m_vertices.rows());

    // Copy underlying data from m_vertices into primative array
    Eigen::Map<List8df>( vertices.data(), m_vertices.rows(), m_vertices.cols() ) = m_vertices;

    glBindBuffer(GL_ARRAY_BUFFER,m_VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    std::vector<int> indices(3 * m_faces.rows());
    Eigen::Map<List3di>( indices.data(), m_faces.rows(), m_faces.cols() ) = m_faces;

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(int), indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8*sizeof(GL_FLOAT), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8*sizeof(GL_FLOAT), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
    

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0); // unbind vertex array
}


void Mesh::CleanUP()
{
    glDeleteVertexArrays(1, &m_VAO);
    glDeleteBuffers(1, &m_VBO);
    glDeleteBuffers(1, &m_EBO);
}

