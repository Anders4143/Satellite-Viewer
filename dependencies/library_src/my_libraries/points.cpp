#include <my_libraries/points.h>


//Shader pointsShader;
//unsigned int VAO, quadVBO, instancesVBO;

float quadVertices[] = {
// pos          // texcoords
-0.5f, -0.5f,    0.0f, 0.0f,
0.5f, -0.5f,    1.0f, 0.0f,
-0.5f,  0.5f,    0.0f, 1.0f,
0.5f,  0.5f,    1.0f, 1.0f
};

const float earth_radius = 6371.0f; //km

glm::vec3 eci2opengl(glm::vec3 eci)
{
    return glm::vec3(eci.x, eci.z, -eci.y)/earth_radius;
}

Points::Points(std::vector<PointInstance> instances, glm::vec3 color) : pointShader("resources/shaders/point.vs", "resources/shaders/point.fs")
{
    num_instances = instances.size();
    pointColor = color;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    //setting up quad buffers
    glGenBuffers(1, &quadVBO);
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4*sizeof(float), (void*)0);//quad coords
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 4*sizeof(float), (void*)(2 * sizeof(float)));//tex coords
    glEnableVertexAttribArray(3);
    
    //setting up instance buffers
    glGenBuffers(1, &instancesVBO);
    glBindBuffer(GL_ARRAY_BUFFER, instancesVBO);
    glBufferData(GL_ARRAY_BUFFER, instances.size() * sizeof(PointInstance), instances.data(), GL_STATIC_DRAW);

    // layout(location = 1): instance position (vec3)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(PointInstance), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribDivisor(1, 1); // Per-instance

    // layout(location = 2): instance size (float)
    glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, sizeof(PointInstance), (void*)(offsetof(PointInstance, size)));
    glEnableVertexAttribArray(2);
    glVertexAttribDivisor(2, 1); // Per-instance

    //glBindVertexArray(0);
}



Points::Points(PointInstance instance, glm::vec3 color) : pointShader("resources/shaders/point.vs", "resources/shaders/point.fs")
{
    num_instances = 1;
    pointColor = color;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    //setting up quad buffers
    glGenBuffers(1, &quadVBO);
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4*sizeof(float), (void*)0);//quad coords
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 4*sizeof(float), (void*)(2 * sizeof(float)));//tex coords
    glEnableVertexAttribArray(3);
    
    //setting up instance buffers
    glGenBuffers(1, &instancesVBO);
    glBindBuffer(GL_ARRAY_BUFFER, instancesVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(PointInstance), &instance, GL_STATIC_DRAW);

    // layout(location = 1): instance position (vec3)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(PointInstance), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribDivisor(1, 1); // Per-instance

    // layout(location = 2): instance size (float)
    glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, sizeof(PointInstance), (void*)(offsetof(PointInstance, size)));
    glEnableVertexAttribArray(2);
    glVertexAttribDivisor(2, 1); // Per-instance

    //glBindVertexArray(0);
}

Points::~Points()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &instancesVBO);
    glDeleteBuffers(1, &quadVBO);
}

void Points::setColor(glm::vec3 color)
{
    pointColor = color;
}

void Points::Draw(Camera& myCamera)
{
    if(num_instances != 0){
        pointShader.use();
        pointShader.setMat4("view", myCamera.GetViewMatrix());
        pointShader.setMat4("projection", myCamera.getProjectionMat());
        pointShader.setVec3("cameraRight", myCamera.Right);
        pointShader.setVec3("cameraUp", myCamera.Up);
        pointShader.setVec3("color", pointColor);
        glBindVertexArray(VAO);
        glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, num_instances);
    }
}

void Points::updateInstanceVBO(PointInstance instance)
{
    glBindBuffer(GL_ARRAY_BUFFER, instancesVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(PointInstance), &instance);
}

void Points::updateInstanceVBO(std::vector<PointInstance> instances)
{
    if(instances.size() <= num_instances)
    {
        glBindBuffer(GL_ARRAY_BUFFER, instancesVBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, instances.size() * sizeof(PointInstance), instances.data());
    }
    else
    {
        std::cout << "ERROR::POINTS::updateInstanceVBO std::vector<PointInstance> instances.size() > num_instances" << std::endl;
    }
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
const glm::vec3 satColor = glm::vec3(0.8, 0.8, 0.0);
const float sat_size = 0.025f;
const double DEG2RAD = M_PI / 180.0;
const int numPointsOrbit = 50;  //number of points each orbit line is made up of


Satellite::Satellite(const OmmRecord& data) :
sat_omm(data),
orbital_elements(to_orbital_elements(sat_omm)),
sgp4(orbital_elements),
sat_instance({glm::vec3(0.0), sat_size}),
sat_point(sat_instance, satColor),
orbit(orbit_dummy_points(), satColor)
{
}

Satellite::Satellite(satelliteData data) :
Satellite(data.omm)
{
}

void Satellite::Draw(Camera& myCamera, DateTime time, bool show_orbits)
{
    vector<OmmRecord> new_omm = apiObj.get_omm_data_queue();
    if(!new_omm.empty())
    {
        try
        {
            update_omm(new_omm.back());
        }
        catch(const std::exception& e)
        {
            // Keep the current elements if the refreshed ones are unusable.
            std::cerr << "Could not update " << get_name() << ": " << e.what() << "\n";
        }
    }
    //updates sat instance to draw with the time provided
    Eci eci = get_eci_coord(time);
    Vector pos = eci.Position();
    glm::vec3 pos_opengl = eci2opengl(glm::vec3(pos.x, pos.y, pos.z));
    sat_instance.pos = pos_opengl;
    sat_point.updateInstanceVBO(sat_instance);
    sat_point.Draw(myCamera);

    if(show_orbits)
    {
        std::vector<glm::vec3> orbit_points = update_orbit(time);
        //std::cout << orbit_points.size() << std::endl;
        orbit.updateLine(orbit_points);
        orbit.Draw(myCamera);
    }
}


void Satellite::ECItoECEF(glm::vec3 eci, double jd, glm::vec3 &ecef)
{
    double gmst = Satellite::GMST(jd);
    double theta = gmst * DEG2RAD;

    ecef.x =  cos(theta) * eci.x + sin(theta) * eci.y;
    ecef.y = -sin(theta) * eci.x + cos(theta) * eci.y;
    ecef.z = eci.z; // No rotation in Z
}

double Satellite::GMST(double jd)
{
    double d = jd - 2451545.0;
    double gmst = 280.46061837 + 360.98564736629 * d;
    gmst = fmod(gmst, 360.0);
    if (gmst < 0) gmst += 360.0;
    return gmst;
}

std::vector<glm::vec3> Satellite::orbit_dummy_points()
{
    std::vector<glm::vec3> points;
    for(int i = 0; i < numPointsOrbit+1; i ++)
    {
        points.push_back(glm::vec3(0.0));
    }
    return points;
}

std::vector<glm::vec3> Satellite::update_orbit(DateTime time)
{
    std::vector<glm::vec3> points;
    double period = orbital_elements.Period();
    double timeStep = period/(double)numPointsOrbit;
    double i = 0.0;
    while(i < period)
    {
        DateTime loopTime = time.AddMinutes(i);
        Eci eci = sgp4.FindPosition(loopTime);
        Vector sgp4Pos = eci.Position();
        points.push_back(eci2opengl(glm::vec3(sgp4Pos.x, sgp4Pos.y, sgp4Pos.z)));
        i += timeStep;
    }
    return points;
}

glm::vec3 Satellite::get_eci_position(DateTime time)
{
    Vector pos = sgp4.FindPosition(time).Position();
    glm::vec3 eci_pos = glm::vec3(pos.x, pos.y, pos.z);
    return eci_pos;
}

glm::vec3 Satellite::get_velocity(DateTime time)
{
    Vector velo = sgp4.FindPosition(time).Velocity();
    glm::vec3 velocity = glm::vec3(velo.x, velo.y, velo.z);
    return velocity;
}

CoordGeodetic Satellite::get_geodetic_coord(DateTime time)
{
    return sgp4.FindPosition(time).ToGeodetic();
}


Eci Satellite::get_eci_coord(DateTime eci_time)
{
    return sgp4.FindPosition(eci_time);
}

satelliteData Satellite::get_sat_data()
{
    return {sat_omm.objectName, sat_omm};
}

std::string Satellite::get_name() const
{
    return sat_omm.objectName;
}

std::string Satellite::get_norad()
{
    return std::to_string(sat_omm.noradCatId);
}

void Satellite::request_omm_update()
{
    apiObj.norad_omm_request(get_norad());
}

void Satellite::update_omm(const OmmRecord& newOmm)
{
    // Build everything first, so a bad record leaves the satellite unchanged.
    OrbitalElements newElements = to_orbital_elements(newOmm);
    SGP4 newSgp4(newElements);
    sat_omm = newOmm;
    orbital_elements = newElements;
    sgp4 = newSgp4;
}



//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------

onEarthPoint::onEarthPoint(double lat, double longt,PointInstance instance, glm::vec3 color) :
latitude(lat),
longitude(longt),
onEarthInstance(instance),
geoCoord(lat, longt, 0.0),
earthPoint(instance, color)
{
}

double onEarthPoint::get_latitude()
{
    return latitude;
}
double onEarthPoint::get_longitude()
{
    return longitude;
}

void onEarthPoint::Draw(Camera& myCamera, DateTime time)
{
    Eci eci = Eci(time, geoCoord);
    Vector pos = eci.Position();
    glm::vec3 openglPos = eci2opengl(glm::vec3(pos.x, pos.y, pos.z));
    onEarthInstance.pos = openglPos;
    earthPoint.updateInstanceVBO(onEarthInstance);
    earthPoint.Draw(myCamera);
}
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------

glm::vec3 red = glm::vec3(0.8, 0.0, 0.0);
PointInstance obsv_instance = {glm::vec3(0.0), 0.0125};
int one_week = 60*24*7;

SatObserver::SatObserver(double lat, double longt, std::string name) :
onEarthPoint(lat, longt, obsv_instance, red), 
obsvName(name),
obsv(lat, longt, 0.0)
{
}

SatObserver::SatObserver(observerData data) :
onEarthPoint(data.latitude, data.longitude, obsv_instance, red),
obsvName(data.name),
obsv(data.latitude, data.longitude, 0.0)
{
}


std::string SatObserver::get_name()
{
    return obsvName;
}

observerData SatObserver::get_obsv_data()
{
    return {latitude, longitude, obsvName};
}

std::vector<observableSat> SatObserver::get_observable_sats(std::vector<std::shared_ptr<Satellite>> &satellites, DateTime time)
{  
    std::vector<observableSat> returnVec;
    for(auto& sat : satellites)
    {
        CoordTopocentric topoCoord = obsv.GetLookAngle(sat->get_eci_coord(time));
        if(topoCoord.elevation >= 0.0)
        {
            returnVec.push_back({sat->get_name(), topoCoord});
        }   
    }
    return returnVec;
}

//-----------------------------------
//to json overloads
void to_json(json& j, const observerData& o)
{
    j = json{
        {"obsvName", o.name},
        {"latitude", o.latitude},
        {"longitude", o.longitude}
    };
}

void from_json(const json& j, observerData& o)
{
    j.at("obsvName").get_to(o.name);
    j.at("latitude").get_to(o.latitude);
    j.at("longitude").get_to(o.longitude);
}

// satelliteData's to_json/from_json are in omm.cpp.