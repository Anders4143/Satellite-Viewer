#pragma once
#include <glad/glad.h>
#include <shader/shader.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <camera/camera.h>

#include <cmath>
#include <iostream>

#include <libsgp4/SGP4.h>
#include <libsgp4/Tle.h>
#include <libsgp4/DateTime.h>
#include <libsgp4/CoordTopocentric.h>
#include <libsgp4/CoordGeodetic.h>
#include <libsgp4/Observer.h>
#include <libsgp4/OrbitalElements.h>

#include <my_libraries/line.h>

struct PointInstance {
    glm::vec3 pos;   // Center of the point
    float size;      // Size of the point (scale factor)
};

using namespace libsgp4;


class Points
{
public:
    Shader pointShader;
    unsigned int VAO, quadVBO, instancesVBO;
    glm::vec3 pointColor;
    unsigned int num_instances;
    
    
    Points(std::vector<PointInstance> instances, glm::vec3 color);
    Points(PointInstance instance, glm::vec3 color);
    virtual ~Points();// = default;

    void setColor(glm::vec3 color);
    virtual void Draw(Camera *myCamera);
};

class Satellite// : public Points
{
public:
    Tle sat_tle;
    SGP4 sgp4;
    PointInstance sat_instance;
    Points sat_point;
    Line orbit;
    DateTime time;
    OrbitalElements orbital_elements;

    
    Satellite(Tle data, DateTime timeVal);


    static void ECItoECEF(glm::vec3 eci, double jd, glm::vec3 &ecef);
    static double GMST(double jd);

    //void Draw(Camera *myCamera) override;
    void Draw(Camera *myCamera, double time_offset, bool show_orbits);
    glm::vec3 get_eci_position();
    glm::vec3 get_velocity();

private:
    void position_update();
    static glm::vec3 calculate_position(Tle data, DateTime timeVal);
    void updateInstanceVBO();
    std::vector<glm::vec3> initialize_orbit(Tle data);
    std::vector<glm::vec3> update_orbit();
    static glm::vec3 eci2opengl(glm::vec3 eci);
};