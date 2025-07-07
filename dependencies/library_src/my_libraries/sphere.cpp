#include <my_libraries/sphere.h>

Sphere::Sphere(float radius, int latitude, int longitude) : shader("resources/shaders/arrow.vs", "resources/shaders/arrow.fs"), radius(radius), latitude(latitude), longitude(latitude)
{
    if(longitude < 3)
    {
        longitude = 3;
    }
    if(latitude < 2)
    {
        latitude = 2;
    }

    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    float delta_lat = M_PI/latitude;
    float delta_long = 2 * M_PI/longitude;
    float lat_angle;
    float long_angle;

    for(int i = 0; i <= latitude; i++)
    {
        lat_angle = M_1_PI / 2 - i * delta_lat;
        float xy = cosf(lat_angle);
        float z = sinf(lat_angle);

        for(int j = 0; j <= longitude; j++)
        {   
            long_angle = j * delta_long;

            float x = xy * cosf(long_angle);
            float y = xy * sinf(long_angle);
            //float z = z;

            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z);
        }
    }

    unsigned int k1, k2; 
    for(int i = 0; i < latitude; i++)
    {
        k1 = i * (longitude + 1);
        k2 = k2 + longitude + 1;

        for(int j = 0; j < longitude; j++, k1++, k2++)
        {
            if(i != 0)
            {
                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(k1 + 1);
            }

            if(i != (latitude - 1))
            {
                indices.push_back(k1 + 1);
                indices.push_back(k2);
                indices.push_back(k2 + 1);
            }
        }
    }

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    // object  1
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * vertices.size(), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(int) * indices.size(), indices.data(), GL_STATIC_DRAW);

    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
}

Sphere::~Sphere()
{
    glDeleteVertexArrays(1, &this->VAO);
    glDeleteBuffers(1, &this->VBO);
    glDeleteBuffers(1, &this->EBO);
}

void Sphere::Draw(glm::mat4 view, glm::mat4 projection)
{
    shader.use();
    shader.setMat4("view", view);
    shader.setMat4("projection", projection);
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, position);
    model = glm::scale(model,glm::vec3(radius));
    shader.setMat4("model", model);
    glBindVertexArray(this->VAO);
    glDrawElements(GL_TRIANGLES, 2*(longitude)*(latitude - 1), GL_UNSIGNED_INT, 0);
}

void Sphere::position_update(glm::vec3 position)
{
    this->position = position;
}