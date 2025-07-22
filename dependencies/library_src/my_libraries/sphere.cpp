#include <my_libraries/sphere.h>

const int Unum = 50; //longitudes
const int Vnum = 50; //lattitudes

Sphere::Sphere() : Model()
{
    m_radius = 1.0f;
    m_center = glm::vec3(0.0f);
    UVSphereMesh(m_radius, Unum, Vnum, m_mesh);
}

Sphere::Sphere(float radius, glm::vec3 position) : Model()
{
    m_radius = radius;
    m_center = position;

    m_model_matrix = glm::translate(m_model_matrix, position);
    UVSphereMesh(m_radius, Unum, Vnum, m_mesh);
}


void Sphere::UVSphereMesh(const float radius, const unsigned int numU, const unsigned int numV, Mesh &mesh)
{
    float uStart = 0.0f;
    float vStart = 0.0f;
    float uEnd = 2*M_PI;
    float vEnd = M_PI;

    float uStep = (uEnd - uStart)/numU;
    float vStep = (vEnd - vStart)/numV;

    List8df vertices(numU*numV*4,8);
    List3di faces(numU*numV*2,3);

    int vIndex = -1;
    int fIndex = -1;
    int eIndex = 0;
    for(int i = 0; i < numU; i++)
    {
        float u = uStart + i*uStep;
        float un = (i+1 == numU) ? uEnd : (u + uStep);
        for(int j = 0; j < numV; j++)
        {
            float v = vStart + j*vStep;
            float vn = (j+1 == numV) ? vEnd : (v + vStep);

            glm::vec3 p0 = radius*glm::vec3(cos(u)*sin(v),cos(v),sin(u)*sin(v)); 
            glm::vec3 n0 = glm::normalize(p0);
            float p0_texU = u / (2.0f * M_PI);
            float p0_texV = v / M_PI;
            glm::vec3 p1 = radius*glm::vec3(cos(u)*sin(vn),cos(vn),sin(u)*sin(vn));
            glm::vec3 n1 = glm::normalize(p1);
            float p1_texU = u / (2.0f * M_PI);
            float p1_texV = vn / M_PI;
            glm::vec3 p2 = radius*glm::vec3(cos(un)*sin(v),cos(v),sin(un)*sin(v)); 
            glm::vec3 n2 = glm::normalize(p2);
            float p2_texU = un / (2.0f * M_PI);
            float p2_texV = v / M_PI;
            glm::vec3 p3 = radius*glm::vec3(cos(un)*sin(vn),cos(vn),sin(un)*sin(vn));
            glm::vec3 n3 = glm::normalize(p3);
            float p3_texU = un / (2.0f * M_PI);
            float p3_texV = vn / M_PI;


            vertices.row(++vIndex) = Eigen::Matrix<float, 8, 1>(p0.x, p0.y, p0.z, n0.x, n0.y, n0.z, p0_texU, p0_texV);
            vertices.row(++vIndex) = Eigen::Matrix<float, 8, 1>(p1.x, p1.y, p1.z, n1.x, n1.y, n1.z, p1_texU, p1_texV);
            vertices.row(++vIndex) = Eigen::Matrix<float, 8, 1>(p2.x, p2.y, p2.z, n2.x, n2.y, n2.z, p2_texU, p2_texV);
            vertices.row(++vIndex) = Eigen::Matrix<float, 8, 1>(p3.x, p3.y, p3.z, n3.x, n3.y, n3.z, p3_texU, p3_texV);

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