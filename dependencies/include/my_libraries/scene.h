#pragma once

#include <libsgp4/SGP4.h>
#include <libsgp4/Tle.h>
#include <libsgp4/DateTime.h>
#include <libsgp4/CoordTopocentric.h>
#include <libsgp4/CoordGeodetic.h>
#include <libsgp4/Observer.h>

#include <my_libraries/points.h>
#include <my_libraries/Earth.h>
#include <my_libraries/ApiHandler.h>
#include <camera/camera.h>

using namespace std;
using namespace libsgp4;

std::vector<PointInstance> createStars(int amount, float size_max, float radius);

class Scene
{
//memebers 
public: 
    ApiHandler apiObj;
    DateTime sceneTime;
    bool drawOrbits;
    Points stars;
    Earth earth;
    Sun sun;
    vector<shared_ptr<Satellite>> satellites;
    vector<shared_ptr<SatObserver>> observers;

    Scene();
    Scene(DateTime time, vector<shared_ptr<Satellite>> sats, vector<shared_ptr<SatObserver>> obvs);

    void add_satellite();
    void add_observer();
    vector<shared_ptr<Satellite>> get_satellites();
    vector<shared_ptr<SatObserver>> get_observers();
    void render_scene(Camera& camera);

    void imgui();
};