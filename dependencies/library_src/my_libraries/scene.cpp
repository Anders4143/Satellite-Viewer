#include <my_libraries/scene.h>


std::vector<PointInstance> createStars(int amount, float size_max, float radius)
{
    //float radius = 20.0;
    float sizeLowerBound = size_max*0.5;
    std::vector<PointInstance> stars;

    for(int i = 0; i < amount; i++){
        float u = M_PI * static_cast<float>(rand())/static_cast<float>(RAND_MAX);
        float v = M_PI * static_cast<float>(rand())/static_cast<float>(RAND_MAX);
        float size = sizeLowerBound + (size_max - sizeLowerBound) * static_cast<float>(rand())/static_cast<float>(RAND_MAX);
        
        float theta = 2.0 * M_PI * u;
        float phi = acos(2.0f * v - 1.0f);

        glm::vec3 position = radius * glm::vec3(sin(phi)*cos(theta), 
                                                sin(phi)*sin(theta),
                                                cos(phi));
        stars.push_back({position, size});
    }

    return stars;
}

int numStars = 8000;
float sizeMax = 20.f;
float radius = 750.0f;
glm::vec3 white = glm::vec3(1.0);

Scene::Scene() :
sceneTime(DateTime::Now()),
drawOrbits(true),
stars(createStars(numStars, sizeMax, radius), white)
{
}

Scene::Scene(DateTime time, vector<shared_ptr<Satellite>> sats, vector<shared_ptr<SatObserver>> obvs) :
sceneTime(time),
drawOrbits(true),
stars(createStars(numStars, sizeMax, radius), white),
satellites(sats),
observers(obvs)
{
}

void Scene::render_scene(Camera& camera)
{


    vector<Tle> newTleData = apiObj.get_tle_data_queue();
    for(auto tle : newTleData)
    {
        add_satellite();
    }

    for (auto& sat : satellites)
    {
        sat->Draw(camera, sceneTime, drawOrbits);
    }

    for (auto& obsv : observers)
    {
        obsv->Draw(camera, sceneTime);
    }

    stars.Draw(camera);

    earth.Draw(camera, sceneTime);
    sun.Draw(camera, sceneTime);
}