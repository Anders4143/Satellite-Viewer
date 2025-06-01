#include <my_libraries/circle.h>

Circle::Circle(float xPos, float yPos, float radius, int steps)
{
    std::vector<float> circle_vec;

    this->xPos = xPos;
    this->yPos = yPos;
    this->radius = radius;
    this->steps = steps;

    float angle = (2*M_PI)/(float)steps;

    float xPrev = 0.0f;
    float yPrev = -radius;

    for(int i = 0; i < steps; i++)
    {
        float xNew =  radius * sin(angle*(i+1));
        float yNew =  -radius * cos(angle*(i+1));
        
        circle_vec.push_back(xPos);
        circle_vec.push_back(yPos);
        circle_vec.push_back(0.0f);

        circle_vec.push_back(xPrev + xPos);
        circle_vec.push_back(yPrev + yPos);
        circle_vec.push_back(0.0f);

        circle_vec.push_back(xNew + xPos);
        circle_vec.push_back(yNew + yPos);
        circle_vec.push_back(0.0f);

        xPrev = xNew;
        yPrev = yNew;
    }

    glGenVertexArrays(1, &this->VAO);
    glGenBuffers(1, &this->VBO);

    glBindVertexArray(Circle::VAO);
    glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
    glBufferData(GL_ARRAY_BUFFER, circle_vec.size() * sizeof(float), circle_vec.data(), GL_STATIC_DRAW);


    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
}


void Circle::Draw()
{
    glBindVertexArray(this->VAO);
    glDrawArrays(GL_TRIANGLE_FAN, 0, (this->steps)*3);
}

Circle::~Circle()
{
    glDeleteVertexArrays(1, &this->VAO);
    glDeleteBuffers(1, &this->VBO);
}


