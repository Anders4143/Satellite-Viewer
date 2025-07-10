#include <my_libraries/sphere.h>


Sphere::Sphere() : Model()
{
    m_radius = 1.0f;
    m_center = glm::vec3(0.0f);
    UVSphereMesh(m_radius, 20, 20, m_mesh);
}

Sphere::Sphere(GLfloat radius, glm::vec3 position) : Model()
{
    m_radius = radius;
    m_center = position;

    m_model_matrix = glm::translate(m_model_matrix, position);
    UVSphereMesh(m_radius, 20, 20, m_mesh);
}


void Sphere::UVSphereMesh(const GLfloat radius, const GLuint numU, const GLuint numV, Mesh &mesh)
{
    GLfloat uStart = 0.0f;
    GLfloat vStart = 0.0f;
    GLfloat uEnd = 2*M_PI;
    GLfloat vEnd = M_PI;

    GLfloat uStep = (uEnd - uStart)/numU;
    GLfloat vStep = (vEnd - vStart)/numV;

    List3df vertices(numU*numV*4,3);
    List3di faces(numU*numV*2,3);

    int vIndex = -1;
    int fIndex = -1;
    int eIndex = 0;
    for(int i = 0; i < numU; i++)
    {
        GLfloat u = uStart + i*uStep;
        GLfloat un = (i+1 == numU) ? uEnd : (u + uStep);
        for(int j = 0; j < numV; j++)
        {
            GLfloat v = vStart + j*vStep;
            GLfloat vn = (j+1 == numV) ? vEnd : (v + vStep);

            glm::vec3 p0 = radius*glm::vec3(cos(u)*sin(v),cos(v),sin(u)*sin(v)); 
            glm::vec3 p1 = radius*glm::vec3(cos(u)*sin(vn),cos(vn),sin(u)*sin(vn));
            glm::vec3 p2 = radius*glm::vec3(cos(un)*sin(v),cos(v),sin(un)*sin(v)); 
            glm::vec3 p3 = radius*glm::vec3(cos(un)*sin(vn),cos(vn),sin(un)*sin(vn));

            vertices.row(++vIndex) = Eigen::Matrix<GLfloat, 3, 1>(p0.x, p0.y, p0.z);
            vertices.row(++vIndex) = Eigen::Matrix<GLfloat, 3, 1>(p1.x, p1.y, p1.z);
            vertices.row(++vIndex) = Eigen::Matrix<GLfloat, 3, 1>(p2.x, p2.y, p2.z);
            vertices.row(++vIndex) = Eigen::Matrix<GLfloat, 3, 1>(p3.x, p3.y, p3.z);

            fIndex++;
            
            faces(fIndex,0) = eIndex+0;
            faces(fIndex,1) = eIndex+2;
            faces(fIndex,2) = eIndex+1;

            fIndex++;

            faces(fIndex,0) = eIndex+2;
            faces(fIndex,1) = eIndex+3;
            faces(fIndex,2) = eIndex+1;

            eIndex += 4;

        }
    }

    mesh = Mesh(vertices,faces);
}