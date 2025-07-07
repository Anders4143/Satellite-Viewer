#include <my_libraries/arrow.h>


float vertices[] = {
    0.0, 0.0, 1.0,
    0.25, 0.0, 0.65,
    -0.25, 0.0, 0.65,

    -0.10, 0.0, 0.0,
    0.10, 0.0, 0.0,
    0.10, 0.0, 0.65,

    0.10, 0.0, 0.65,
    -0.10, 0.0, 0.65,
    -0.10, 0.0, 0.0,
};

Arrow::Arrow(int length, glm::vec3 position, glm::vec3 direction) : shader("resources/shaders/arrow.vs", "resources/shaders/arrow.fs"), length(length), position(position), direction(direction)
{
    //Shader arrow("resources/shaders/arrow.vs", "resources/shaders/arrow.fs");
    //Shader arrow("../../../resources/shaders/arrow.vs", "../../../resources/shaders/arrow.fs");
    //shader = &arrow;

    glGenVertexArrays(1, &this->VAO);
    glGenBuffers(1, &this->VBO);

    glBindVertexArray(this->VAO);
    glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);


    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
}

Arrow::~Arrow()
{
    glDeleteVertexArrays(1, &this->VAO);
    glDeleteBuffers(1, &this->VBO);
}

void Arrow::Draw(glm::mat4 view, glm::mat4 projection)
{
    shader.use();
    shader.setMat4("view", view);
    shader.setMat4("projection", projection);

    glm::mat4 rot = glm::mat4(1.0f);
    glm::vec3 up = glm::vec3(0.0f, 0.0f, 1.0f);
    rot = glm::inverse(glm::lookAt(glm::vec3(0.0f), direction, up));
    glm::mat4 model = glm::translate(glm::mat4(1.0f), position) * rot * glm::scale(glm::mat4(1.0f), glm::vec3(length));

    shader.setMat4("model", model);

    glBindVertexArray(this->VAO);
    glDrawArrays(GL_TRIANGLES, 0, 9);
}

void Arrow::position_update(glm::vec3 position)
{
    this->position = position;
}

void Arrow::direction_update(glm::vec3 direction)
{
    this->direction = direction;
}

