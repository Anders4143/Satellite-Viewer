#include <my_libraries/Earth.h>

const float earth_radius = 6371.0f; //km
glm::vec3 sun_size = glm::vec3(109.2);

glm::vec3 get_sun_position(DateTime timeVal)
{
    //DateTime now = *timeVal;
    SolarPosition sun;
    Eci eci_position = sun.FindPosition(timeVal);
    Vector pos = eci_position.Position();
    glm::vec3 opengl_pos = glm::vec3(pos.x, pos.z, -pos.y);
    return opengl_pos/earth_radius;
};

float get_earth_rotation(DateTime *timeVal)
{
    double julian = timeVal->ToJulian();
    double d = julian - 2451545.0;
    double gmst = 280.46061837 + 360.98564736629 * d;
    gmst = fmod(gmst, 360.0);
    if (gmst < 0) gmst += 360.0;
    return gmst;
}

Earth::Earth(DateTime timeVal) : earth(Sphere()), earthShader("resources/shaders/earth.vs", "resources/shaders/earth.fs"), time(timeVal)
{
    add_texture("resources/textures/EarthTexture.png");
    add_texture("resources/textures/8k_earth_nightmap.jpg");
    add_texture("resources/textures/8k_earth_clouds.jpg");
}

void Earth::add_texture(const char* texturePath)
{
    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE); // Optional: prevent seam at poles
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, nrChannels;
    unsigned char *data = stbi_load(texturePath, &width, &height, &nrChannels, 0);
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else{
        std::cout << "Failed to load texture" << std::endl;
    }
    stbi_image_free(data);
    textures.push_back(texture);
}

void Earth::Draw(Camera *sceneCamera, double draw_offset)
{
    time = DateTime::Now().AddHours(draw_offset);
    earthShader.use();
    earthShader.setMat4("view", sceneCamera->GetViewMatrix());
    earthShader.setMat4("projection", sceneCamera->getProjectionMat());
    earthShader.setVec3("lightColor", glm::vec3(1.0));
    earthShader.setVec3("lightPos", get_sun_position(time));
    earthShader.setVec3("viewPos", sceneCamera->Position);
    earthShader.setInt("dayTexture",0);
    earthShader.setInt("nightTexture",1);
    earthShader.setInt("cloudTexture",2);
    earthShader.setFloat("time",glfwGetTime()); //used to add moving effect to cloud
    GLuint earthVAO = earth.GetMesh().GetVAO();
    glm::mat4 model = earth.GetModelMatrix();
    //model aligns with ecef coords at 180 degrees
    //+ roation to be in eci coord space
    glm::mat4 rotation = glm::rotate(model, glm::radians(180.0f + get_rotation()), glm::vec3(0.0, 1.0, 0.0));
    model = rotation * model;
    earthShader.setMat4("model", model);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textures[0]);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, textures[1]);
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, textures[2]);
    glBindVertexArray(earthVAO);
    glDrawElements(GL_TRIANGLES, 2*earth.GetMesh().GetNumEdges(), GL_UNSIGNED_INT, 0);
}

//gets angle of rotation of earth from ecef -> eci
float Earth::get_rotation()
{
    //DateTime now = DateTime::Now();
    double julian = time.ToJulian();
    double d = julian - 2451545.0;
    double gmst = 280.46061837 + 360.98564736629 * d;
    gmst = fmod(gmst, 360.0);
    if (gmst < 0) gmst += 360.0;
    return gmst;
}


Sun::Sun(DateTime timeVal) : sun(Sphere()), sunShader("resources/shaders/sun.vs","resources/shaders/sun.fs"), time(timeVal)
{
    add_texture("resources/textures/2k_sun.jpg");
}

void Sun::add_texture(const char* texturePath)
{
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE); // Optional: prevent seam at poles
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, nrChannels;
    unsigned char *data = stbi_load(texturePath, &width, &height, &nrChannels, 0);
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else{
        std::cout << "Failed to load texture" << std::endl;
    }
    stbi_image_free(data);
}

void Sun::Draw(Camera *sceneCamera, double time_offset)
{
    time = DateTime::Now().AddHours(time_offset);
    sunShader.use();
    sunShader.setMat4("projection",sceneCamera->getProjectionMat());
    sunShader.setMat4("view",sceneCamera->GetViewMatrix());
    glm::mat4 model = sun.GetModelMatrix();
    model = glm::scale(model, sun_size);
    glm::vec3 sun_pos = get_sun_position(time);
    sun_pos = sun_pos/glm::vec3(125.0);
    model = glm::translate(model, sun_pos);
    sunShader.setMat4("model",model);
    sunShader.setInt("sunTexture", 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);
    glBindVertexArray(sun.GetMesh().GetVAO());
    glDrawElements(GL_TRIANGLES, 2*sun.GetMesh().GetNumEdges(), GL_UNSIGNED_INT, 0);
}