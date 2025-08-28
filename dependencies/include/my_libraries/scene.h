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

#include <imgui.h>
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include <iostream>

using namespace std;
using namespace libsgp4;

std::vector<PointInstance> createStars(int amount, float size_max, float radius);

class Scene
{
//memebers 
public: 
    bool imguiFocus = false;

    ApiHandler apiObj;

    DateTime sceneTime;
    double time_offset = 0.0;
    DateTime drawTime;

    bool drawOrbits;
    Points stars;
    Earth earth;
    Sun sun;
    vector<shared_ptr<Satellite>> satellites;
    vector<shared_ptr<SatObserver>> observers;

    Scene();
    Scene(DateTime time, vector<shared_ptr<Satellite>> sats, vector<shared_ptr<SatObserver>> obvs);

    void add_satellite(Tle tle);
    void add_observer(double lat, double longt, std::string name);
    vector<shared_ptr<Satellite>> get_satellites();
    vector<shared_ptr<SatObserver>> get_observers();
    void render_scene(Camera& camera, ImGuiIO& io);

    bool get_imgui_focus_status();

    void imgui(ImGuiIO& io);
};