#include <my_libraries/points.h>


//Shader pointsShader;
//unsigned int VAO, quadVBO, instancesVBO;

float quadVertices[] = {
// pos          // texcoords
-0.5f, -0.5f,    0.0f, 0.0f,
0.5f, -0.5f,    1.0f, 0.0f,
-0.5f,  0.5f,    0.0f, 1.0f,
0.5f,  0.5f,    1.0f, 1.0f
};


Points::Points(std::vector<PointInstance> instances, glm::vec3 color) : pointShader("resources/shaders/point.vs", "resources/shaders/point.fs")
{
    num_instances = instances.size();
    pointColor = color;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    //setting up quad buffers
    glGenBuffers(1, &quadVBO);
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4*sizeof(float), (void*)0);//quad coords
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 4*sizeof(float), (void*)(2 * sizeof(float)));//tex coords
    glEnableVertexAttribArray(3);
    
    //setting up instance buffers
    glGenBuffers(1, &instancesVBO);
    glBindBuffer(GL_ARRAY_BUFFER, instancesVBO);
    glBufferData(GL_ARRAY_BUFFER, instances.size() * sizeof(PointInstance), instances.data(), GL_STATIC_DRAW);

    // layout(location = 1): instance position (vec3)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(PointInstance), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribDivisor(1, 1); // Per-instance

    // layout(location = 2): instance size (float)
    glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, sizeof(PointInstance), (void*)(offsetof(PointInstance, size)));
    glEnableVertexAttribArray(2);
    glVertexAttribDivisor(2, 1); // Per-instance

    glBindVertexArray(0);
}

Points::Points(PointInstance instance, glm::vec3 color) : pointShader("resources/shaders/point.vs", "resources/shaders/point.fs")
{
    num_instances = 1;
    pointColor = color;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    //setting up quad buffers
    glGenBuffers(1, &quadVBO);
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4*sizeof(float), (void*)0);//quad coords
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 4*sizeof(float), (void*)(2 * sizeof(float)));//tex coords
    glEnableVertexAttribArray(3);
    
    //setting up instance buffers
    glGenBuffers(1, &instancesVBO);
    glBindBuffer(GL_ARRAY_BUFFER, instancesVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(PointInstance), &instance, GL_STATIC_DRAW);

    // layout(location = 1): instance position (vec3)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(PointInstance), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribDivisor(1, 1); // Per-instance

    // layout(location = 2): instance size (float)
    glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, sizeof(PointInstance), (void*)(offsetof(PointInstance, size)));
    glEnableVertexAttribArray(2);
    glVertexAttribDivisor(2, 1); // Per-instance

    glBindVertexArray(0);
}

Points::~Points()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &instancesVBO);
    glDeleteBuffers(1, &quadVBO);

}

void Points::setColor(glm::vec3 color)
{
    pointColor = color;
}

void Points::Draw(Camera *myCamera)
{
    pointShader.use();
    pointShader.setMat4("view", myCamera->GetViewMatrix());
    pointShader.setMat4("projection", myCamera->getProjectionMat());
    pointShader.setVec3("cameraRight", myCamera->Right);
    pointShader.setVec3("cameraUp", myCamera->Up);
    pointShader.setVec3("color", pointColor);
    glBindVertexArray(VAO);
    glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, num_instances);
}
