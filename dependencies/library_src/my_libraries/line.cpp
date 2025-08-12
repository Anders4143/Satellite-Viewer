#include <my_libraries/line.h>


const glm::vec3 satColor = glm::vec3(0.8, 0.8, 0.0);

Line::Line(std::vector<glm::vec3> vertices, glm::vec3 color) : lineShader("resources/shaders/line.vs", "resources/shaders/line.fs"), num_vertices(vertices.size()), line_color(color)
{
    glGenVertexArrays(1, & VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, 3*vertices.size()*sizeof(float), vertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
};

Line::~Line()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void Line::Draw(Camera *sceneCamera)
{
    lineShader.use();
    lineShader.setMat4("model", glm::mat4(1.0));
    lineShader.setMat4("view", sceneCamera->GetViewMatrix());
    lineShader.setMat4("projection", sceneCamera->getProjectionMat());
    lineShader.setVec3("color", line_color);
    glBindVertexArray(VAO);
    glDrawArrays(GL_LINE_STRIP, 0, num_vertices);
}

void Line::updateLine(std::vector<glm::vec3> new_line)
{
    num_vertices = new_line.size();
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, 3*new_line.size()*sizeof(float), new_line.data());
}