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

glm::vec3 get_sun_position(DateTime *timeVal);
float get_earth_rotation(DateTime *timeVal);

class Earth
{
public:
    Sphere earth;
    Shader earthShader;
    std::vector<unsigned int> textures;
    DateTime time;

    Earth(DateTime timeVal);

    void Draw(Camera *sceneCamera, double time_offset);
private:
    void add_texture(const char* texturePath);
    float get_rotation();
};

class Sun
{
public:
    Sphere sun;
    Shader sunShader;
    unsigned int texture;
    DateTime time;

    Sun(DateTime timeVal);

    void Draw(Camera *sceneCamera, double time_offset);
private:
    void add_texture(const char* texturePath);
};