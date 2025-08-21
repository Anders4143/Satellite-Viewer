#pragma once
#include <my_libraries/sphere.h>
#include <shader/shader.h>
#include <camera/camera.h>
#include <stb_image/stb_image.h>
#include <GLFW/glfw3.h>
#include <libsgp4/SGP4.h>
#include <libsgp4/Tle.h>
#include <libsgp4/DateTime.h>
#include <libsgp4/CoordTopocentric.h>
#include <libsgp4/CoordGeodetic.h>
#include <libsgp4/Observer.h>
#include <libsgp4/SolarPosition.h>

using namespace libsgp4;

glm::vec3 get_sun_position(DateTime timeVal);
float get_earth_rotation(DateTime timeVal);

class Earth
{
public:
    Sphere earth;
    Shader earthShader;
    std::vector<unsigned int> textures;

    Earth();

    void Draw(Camera& sceneCamera, DateTime time);
private:
    void add_texture(const char* texturePath);
};

class Sun
{
public:
    Sphere sun;
    Shader sunShader;
    unsigned int texture;

    Sun();

    void Draw(Camera& sceneCamera, DateTime time);
private:
    void add_texture(const char* texturePath);
};