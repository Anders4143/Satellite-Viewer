#include <my_libraries/line.h>

Line::Line(std::vector<glm::vec3> vertices, glm::vec3 color) : 
lineShader("resources/shaders/line.vs", "resources/shaders/line.fs"), 
num_vertices(vertices.size()), 
line_color(color)
{
    std::vector<lineVertex> line_vertices;   
    for(size_t i = 0; i < vertices.size(); i++)
    {
        float t = float(i)/float(vertices.size() - 1);
        float alpha = 1.0 - t;
        line_vertices.push_back({vertices[i], alpha});
        alphas.push_back(alpha);
    }
    glGenVertexArrays(1, & VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, line_vertices.size()*sizeof(lineVertex), &line_vertices[0], GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(lineVertex), (void*)0);

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, sizeof(lineVertex), (void*)offsetof(lineVertex,alpha));

    glBindVertexArray(0);

};

Line::~Line()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void Line::Draw(Camera& sceneCamera)
{
    lineShader.use();
    lineShader.setMat4("model", glm::mat4(1.0));
    lineShader.setMat4("view", sceneCamera.GetViewMatrix());
    lineShader.setMat4("projection", sceneCamera.getProjectionMat());
    lineShader.setVec3("color", line_color);
    glBindVertexArray(VAO);
    glDrawArrays(GL_LINE_LOOP, 0, num_vertices);
}

void Line::updateLine(std::vector<glm::vec3> new_line)
{
    num_vertices = new_line.size();
    std::vector<lineVertex> newLineVertices;
    for(size_t i = 0; i < new_line.size(); i++)
    {
        newLineVertices.push_back({new_line[i],alphas[i]});
    }
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, newLineVertices.size()*sizeof(lineVertex), &newLineVertices[0]);
}