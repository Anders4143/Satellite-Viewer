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
#include <fstream>
#include <filesystem>

#include <nlohmann/json.hpp>

using json = nlohmann::json;
using namespace std;
using namespace libsgp4;

std::vector<PointInstance> createStars(int amount, float size_max, float radius);
void scene_error_popup(const char* popupId, string& error);

struct sceneData 
{
    string name;
    int64_t dateTicks;
    vector<observerData> oData;
    vector<satelliteData> sData;
};

void to_json(json& j, const sceneData& sc);
void from_json(json& j, const sceneData& sc);

class Scene
{
public: 
    bool imguiFocus = false;

    ApiHandler apiObj;

    //string sceneName = "";
    DateTime sceneTime;
    double time_offset = 0.0;
    DateTime drawTime;

    bool drawOrbits;
    Points stars;
    Earth earth;
    Sun sun;
    vector<shared_ptr<Satellite>> satellites;
    vector<shared_ptr<SatObserver>> observers;

    // Saved scenes shown in the Load window; read once when it's opened.
    vector<sceneData> savedScenes;
    string loadError;

    Scene();
    Scene(DateTime time, vector<shared_ptr<Satellite>> sats, vector<shared_ptr<SatObserver>> obvs);

    void add_satellite(const OmmRecord& omm);
    void add_observer(double lat, double longt, std::string name);
    vector<shared_ptr<Satellite>> get_satellites();
    vector<shared_ptr<SatObserver>> get_observers();
    void render_scene(Camera& camera, ImGuiIO& io, float deltaTime);
    bool save_scene(string name, string& error);
    void clear_scene();
    void load_scene(sceneData scene);
    vector<string> get_saved_scenes(); //returns a a vector containing the names of all saved scenes
    bool get_imgui_focus_status();
    void imgui(ImGuiIO& io, float deltaTime);
    vector<satelliteData> get_sat_data();
    vector<observerData> get_observer_data();
    json get_json_save_file();
    bool read_saved_scenes(vector<sceneData>& scenes, string& error);
    void update_orbital_data();
};