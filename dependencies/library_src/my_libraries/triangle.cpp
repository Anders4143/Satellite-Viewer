#include <my_libraries/triangle.h>

// contructor
Triangle::Triangle(float xPos, float yPos, float cntd_dist)
{
    std::vector<float> triangle_vec;

    this->xPos = xPos;
    this->yPos = yPos;
    this->cntd_dist = cntd_dist;
    
    float angle = 30*M_PI/180;

    float x_dif = cntd_dist*cos(angle);
    float y_dif = cntd_dist*sin(angle); 

    triangle_vec.push_back(xPos); //x
    triangle_vec.push_back(yPos+cntd_dist); //y
    triangle_vec.push_back(0.0); //z

    triangle_vec.push_back(xPos+x_dif); //x
    triangle_vec.push_back(yPos-y_dif); //y
    triangle_vec.push_back(0.0); //z

    triangle_vec.push_back(xPos-x_dif); //x
    triangle_vec.push_back(yPos-y_dif); //y
    triangle_vec.push_back(0.0); //z


    glGenVertexArrays(1, &this->VAO);
    glGenBuffers(1, &this->VBO);

    glBindVertexArray(Triangle::VAO);
    glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
    glBufferData(GL_ARRAY_BUFFER, triangle_vec.size() * sizeof(float), triangle_vec.data(), GL_STATIC_DRAW);


    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
}

// destructor
Triangle::~Triangle()
{
    glDeleteVertexArrays(1, &this->VAO);
    glDeleteBuffers(1, &this->VBO);
}
// draws the circle
void Triangle::Draw()
{
    glBindVertexArray(this->VAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}