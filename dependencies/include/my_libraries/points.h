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
#include <my_libraries/Earth.h>

#include <my_libraries/ApiHandler.h>

#include <nlohmann/json.hpp>
using json = nlohmann::json;

struct PointInstance {
    glm::vec3 pos;   // Center of the point
    float size;      // Size of the point (scale factor)
};

using namespace libsgp4;

glm::vec3 eci2opengl(glm::vec3 eci);

class Points
{
public:
    Shader pointShader;
    unsigned int VAO, quadVBO, instancesVBO;
    glm::vec3 pointColor;
    unsigned int num_instances;
    
    
    Points(PointInstance instance, glm::vec3 color);
    Points(std::vector<PointInstance> instances, glm::vec3 color);
    ~Points();// = default;

    void setColor(glm::vec3 color);
    virtual void Draw(Camera& myCamera);

    void updateInstanceVBO(PointInstance instance);
    void updateInstanceVBO(std::vector<PointInstance> instances);
};

// satelliteData (the scene-save form of a satellite) and OmmRecord live in
// my_libraries/omm.h, which ApiHandler.h includes.

class Satellite
{
public:
    // Order matters: members are built in this order, and sgp4 is built
    // from orbital_elements, which is built from sat_omm.
    OmmRecord sat_omm;
    OrbitalElements orbital_elements;
    SGP4 sgp4;
    PointInstance sat_instance;
    Points sat_point;
    Line orbit;
    ApiHandler apiObj;

    Satellite(const OmmRecord& data);
    Satellite(satelliteData data);

    static void ECItoECEF(glm::vec3 eci, double jd, glm::vec3 &ecef);
    static double GMST(double jd);

    //void Draw(Camera *myCamera) override;
    void Draw(Camera& myCamera, DateTime time, bool show_orbits);
    glm::vec3 get_eci_position(DateTime time); // returns vector of x, y, z values for eci position
    glm::vec3 get_velocity(DateTime time);
    CoordGeodetic get_geodetic_coord(DateTime time);
    Eci get_eci_coord(DateTime time);
    satelliteData get_sat_data();
    std::string get_name() const;
    std::string get_norad();
    void request_omm_update();
    void update_omm(const OmmRecord& newOmm);

private:
    //std::vector<glm::vec3> initialize_orbit(Tle data);
    std::vector<glm::vec3> update_orbit(DateTime time);
    std::vector<glm::vec3> orbit_dummy_points();
};


class onEarthPoint
{
public:
    double latitude;
    double longitude;
    PointInstance onEarthInstance;
    CoordGeodetic geoCoord;
    Points earthPoint;

    double get_latitude();
    double get_longitude();

    onEarthPoint(double lat, double longt, PointInstance instance, glm::vec3 color);

    void Draw(Camera& myCamera, DateTime time);
};

struct observablePeriod
{
    DateTime Start;
    DateTime End;
};

struct observableSat
{
    //std::shared_ptr<Satellite> sat;
    std::string satName;
    //bool observable;
    CoordTopocentric topoCoord;
    //std::vector<observablePeriod> observation_periods;
};

struct observerData
{
    double latitude;
    double longitude;
    std::string name;
};

void to_json(json& j, const observerData& o);
void from_json(const json& j, observerData& o);

class SatObserver : public onEarthPoint
{
public:
    std::string obsvName;
    Observer obsv;

    SatObserver(double lat, double longt, std::string name);
    SatObserver(observerData data);

    std::string get_name();
    std::vector<observableSat> get_observable_sats(std::vector<std::shared_ptr<Satellite>> &satellites, DateTime time);
    observerData get_obsv_data();
};