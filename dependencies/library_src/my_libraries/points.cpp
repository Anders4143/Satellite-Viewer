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

void Points::Draw(Camera *myCamera)
{
    if(num_instances != 0){
        pointShader.use();
        pointShader.setMat4("view", myCamera->GetViewMatrix());
        pointShader.setMat4("projection", myCamera->getProjectionMat());
        pointShader.setVec3("cameraRight", myCamera->Right);
        pointShader.setVec3("cameraUp", myCamera->Up);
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


Satellite::Satellite(Tle data, DateTime timeVal) : 
sat_tle(data), 
sgp4(SGP4(data)), 
sat_instance({glm::vec3(0.0), sat_size}),
sat_point(sat_instance, satColor),
orbit(initialize_orbit(data), satColor),
time(timeVal),
orbital_elements(data)
{
}

void Satellite::Draw(Camera *myCamera, double time_offset, bool show_orbits)
{
    time = DateTime::Now().AddHours(time_offset);
    position_update();
    sat_point.Draw(myCamera);
    if(show_orbits)
    {
        orbit.updateLine(update_orbit());
        orbit.Draw(myCamera);
    }
}


glm::vec3 Satellite::calculate_position(Tle data, DateTime timeVal)
{
    SGP4 sgp4(data);
    Eci eci = sgp4.FindPosition(timeVal);
    Vector position = eci.Position();

    glm::vec3 position_eci = glm::vec3(position.x, position.y, position.z);

    //eci coordinate system has z through the earths pole however is the opengl the y axis
    //points throught the norht pole. there gor i roate the coordinates given to correct fo this
    glm::vec3 opengl_coords = glm::vec3(position_eci.x, position_eci.z, -position_eci.y);
    return (opengl_coords/earth_radius);
}
    

void Satellite::position_update()
{
    Eci eci = sgp4.FindPosition(time);
    Vector sgp4_position = eci.Position();

    glm::vec3 position_eci = glm::vec3(sgp4_position.x, sgp4_position.y, sgp4_position.z);
    //eci coordinate system has z through the earths pole however in the opengl the y axis
    //points throught the norht pole. there gor i roate the coordinates given to correct fo this
    glm::vec3 opengl_coords = glm::vec3(position_eci.x, position_eci.z, -position_eci.y);
    sat_instance.pos = opengl_coords/earth_radius;
    sat_point.updateInstanceVBO(sat_instance);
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

//glm::vec3 Satellite::eci2opengl(glm::vec3 eci)
//{
//    return glm::vec3(eci.x, eci.z, -eci.y)/earth_radius;
//}

std::vector<glm::vec3> Satellite::initialize_orbit(Tle data)
{
    SGP4 orbit_sgp4(data);
    std::vector<glm::vec3> points;
    double mean_motion = sat_tle.MeanMotion();
    double period = (60*24)/mean_motion; //period in minutes
    DateTime now = DateTime::Now();
    DateTime one_orbit = now.AddMinutes(period);
    while(now < one_orbit)
    {
        Eci eci = orbit_sgp4.FindPosition(now);
        Vector sgp4_position = eci.Position();
        points.push_back(eci2opengl(glm::vec3(sgp4_position.x, sgp4_position.y, sgp4_position.z)));
        now = now.AddMinutes(1.0);
    }
    Eci eci = orbit_sgp4.FindPosition(one_orbit);
    Vector sgp4_position = eci.Position();
    points.push_back(eci2opengl(glm::vec3(sgp4_position.x, sgp4_position.y, sgp4_position.z)));
    return points;
}

std::vector<glm::vec3> Satellite::update_orbit()
{
    std::vector<glm::vec3> points;
    double mean_motion = sat_tle.MeanMotion();
    double period = orbital_elements.Period();
    DateTime now = time;
    DateTime one_orbit = now.AddMinutes(period);
    while(now < one_orbit)
    {
        Eci eci = sgp4.FindPosition(now);
        Vector sgp4_position = eci.Position();
        points.push_back(eci2opengl(glm::vec3(sgp4_position.x, sgp4_position.y, sgp4_position.z)));
        now = now.AddMinutes(1.0);
    }
    Eci eci = sgp4.FindPosition(one_orbit);
    Vector sgp4_position = eci.Position();
    points.push_back(eci2opengl(glm::vec3(sgp4_position.x, sgp4_position.y, sgp4_position.z)));
    return points;
}

glm::vec3 Satellite::get_eci_position()
{
    Vector pos = sgp4.FindPosition(time).Position();
    glm::vec3 eci_pos = glm::vec3(pos.x, pos.y, pos.z);
    return eci_pos;
}

glm::vec3 Satellite::get_velocity()
{
    Vector velo = sgp4.FindPosition(time).Velocity();
    glm::vec3 velocity = glm::vec3(velo.x, velo.y, velo.z);
    return velocity;
}

CoordGeodetic Satellite::get_geodetic_coord()
{
    return sgp4.FindPosition(time).ToGeodetic();
}

Eci Satellite::get_eci_coord()
{
    return sgp4.FindPosition(time);
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------

onEarthPoint::onEarthPoint(double lat, double longt, DateTime scene_time, PointInstance instance, glm::vec3 color) :
latitude(lat),
longitude(longt),
onEarthInstance(instance),
geoCoord(lat, longt, 0.0),
time(scene_time),
on_earth_point(instance, color)
{
}

void onEarthPoint::Draw(Camera *myCamera, double time_offset)
{
    time = DateTime::Now().AddHours(time_offset);
    onEarthInstance.pos = get_opengl_position();
    on_earth_point.updateInstanceVBO(onEarthInstance);
    on_earth_point.Draw(myCamera);
}

glm::vec3 onEarthPoint::get_opengl_position()
{
    Eci test_coord = Eci(time, geoCoord);
    Vector pos = test_coord.Position();
    glm::vec3 eci_test = glm::vec3(pos.x, pos.y, pos.z);
    glm::vec3 glpos = eci2opengl(eci_test);
    return glpos;
}


glm::vec3 red = glm::vec3(0.8, 0.0, 0.0);
PointInstance obsv_instance = {glm::vec3(0.0), 0.0125};

SatObserver::SatObserver(double lat, double longt) : 
onEarthPoint(lat, longt, DateTime::Now(), obsv_instance, red), 
obsv(lat, longt, 0.0)
{

}

std::vector<observableSat> SatObserver::get_observable_sats(std::vector<std::unique_ptr<Satellite>> *satellites)
{
    std::vector<observableSat> return_vec;
    for(auto& sat : *satellites)
    {
        CoordTopocentric topoCoord = obsv.GetLookAngle(sat->get_eci_coord());
        if(topoCoord.elevation < 0.0)
            continue;
        return_vec.push_back({sat->sat_tle.Name(),topoCoord});
    }
    return return_vec;
}