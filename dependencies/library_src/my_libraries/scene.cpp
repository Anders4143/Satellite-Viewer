#include <my_libraries/scene.h>


std::vector<PointInstance> createStars(int amount, float size_max, float starRadius)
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

        glm::vec3 position = starRadius * glm::vec3(sin(phi)*cos(theta), 
                                                sin(phi)*sin(theta),
                                                cos(phi));
        stars.push_back({position, size});
    }

    return stars;
}

void to_json(json& j, const sceneData& sc)
{
    j = json{
        {"sceneName", sc.name},
        {"dateTicks", sc.dateTicks},
        {"observers", sc.oData},
        {"satellites", sc.sData}
    };
}

void from_json(const json& j, sceneData& sc)
{
    j.at("sceneName").get_to(sc.name);
    j.at("dateTicks").get_to(sc.dateTicks);
    j.at("observers").get_to(sc.oData);
    j.at("satellites").get_to(sc.sData);
}

int numStars = 8000;
float sizeMax = 2.0f;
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

void Scene::clear_scene()
{
    satellites.clear();
    observers.clear();
    time_offset = 0.0;
    sceneTime = DateTime::Now();
}

vector<satelliteData> Scene::get_sat_data()
{
    vector<satelliteData> returnVec;
    for(auto& sat : satellites)
    {
        returnVec.push_back(sat->get_sat_data());
    }
    return returnVec;
}

vector<observerData> Scene::get_observer_data()
{
    vector<observerData> returnVec;
    for(auto& obsv : observers)
    {
        returnVec.push_back(obsv->get_obsv_data());
    }
    return returnVec;
}

json Scene::get_json_save_file()
{
    const string fileName = "save_files/scene_saves.json";
    json Scenes;
    ifstream inSaveFile(fileName);
    if(inSaveFile.is_open())
    {
        try
        {
            inSaveFile >> Scenes;
        }
        catch(const std::exception& e)
        {
            std::cerr << "Error parsing JSON, starting fresh: " << e.what() << "\n";
            Scenes = json::array();
        }
    }
    return Scenes;
}

// Reads every saved scene into `scenes`. Returns false and sets `error` to a
// message for the UI when there is nothing to load or the save file is unreadable.
bool Scene::read_saved_scenes(vector<sceneData>& scenes, string& error)
{
    const std::filesystem::path fileName = "save_files/scene_saves.json";
    scenes.clear();

    std::error_code ec;
    if(!std::filesystem::exists(fileName, ec))
    {
        error = "-No saved scenes yet. Use \"Save Scene\" to save one first.\n";
        return false;
    }

    ifstream inSaveFile(fileName);
    if(!inSaveFile.is_open())
    {
        error = "-Could not open " + fileName.string() + "\n";
        return false;
    }

    json Scenes;
    try
    {
        inSaveFile >> Scenes;
    }
    catch(const std::exception& e)
    {
        // An empty file (e.g. saving was interrupted) also ends up here.
        if(std::filesystem::file_size(fileName, ec) == 0)
        {
            error = "-No saved scenes yet. Use \"Save Scene\" to save one first.\n";
        }
        else
        {
            std::cerr << "Error parsing " << fileName.string() << ": " << e.what() << "\n";
            error = "-The save file is damaged and could not be read:\n " + fileName.string() + "\n";
        }
        return false;
    }

    if(!Scenes.is_array() || Scenes.empty())
    {
        error = "-No saved scenes yet. Use \"Save Scene\" to save one first.\n";
        return false;
    }

    // Load whatever entries are valid; skip and report any that aren't.
    int skipped = 0;
    for(auto& entry : Scenes)
    {
        try
        {
            scenes.push_back(entry.get<sceneData>());
        }
        catch(const std::exception& e)
        {
            std::cerr << "Skipping invalid saved scene: " << e.what() << "\n";
            skipped++;
        }
    }

    if(scenes.empty())
    {
        error = "-None of the saved scenes could be read. The save file may be damaged.\n";
        return false;
    }
    if(skipped > 0)
    {
        std::cerr << skipped << " saved scene(s) could not be read and were skipped.\n";
    }
    return true;
}

// Saves the current scene under `name`. On failure returns false and sets
// `error` to a message for the UI (duplicate name, or the file can't be written).
bool Scene::save_scene(string name, string& error)
{
    const std::filesystem::path saveDir = "save_files";
    const std::filesystem::path fileName = saveDir / "scene_saves.json";
    sceneData sceneState = {name, sceneTime.Ticks(), get_observer_data(), get_sat_data()};
    json Scenes;
    ifstream inSaveFile(fileName);
    if(inSaveFile.is_open())
    {
        try
        {
            inSaveFile >> Scenes;
        }
        catch(const std::exception& e)
        {
            std::cerr << "Error parsing JSON, starting fresh: " << e.what() << "\n";
            Scenes = json::array();
        }
    }

    for(auto& i : Scenes)
    {
        if(name == i["sceneName"])
        {
            cout << "duplicate name" << endl;
            error = "-Scene already saved with this name\n";
            return false;
        }
    }

    Scenes.push_back(sceneState);

    // Create save_files/ if it's missing (e.g. it was deleted).
    std::error_code ec;
    std::filesystem::create_directories(saveDir, ec);
    if(ec)
    {
        error = "-Could not create the save_files folder: " + ec.message() + "\n";
        std::cerr << error;
        return false;
    }

    ofstream outSaveFile(fileName);
    if(!outSaveFile.is_open())
    {
        error = "-Could not open " + fileName.string() + " for writing\n";
        std::cerr << error;
        return false;
    }
    outSaveFile << Scenes.dump(4);
    outSaveFile.close();
    if(outSaveFile.fail())
    {
        error = "-Failed to write " + fileName.string() + "\n";
        std::cerr << error;
        return false;
    }

    // Only clear the scene once it has actually been saved.
    clear_scene();

    return true;
}

void Scene::load_scene(sceneData scene)
{
    cout << "trying to load scene" << endl;
    clear_scene();
    sceneTime = DateTime(scene.dateTicks);
    for(auto& sat : scene.sData)
    {
        satellites.emplace_back(new Satellite(sat));
    }
    for(auto& obsv : scene.oData)
    {
        observers.emplace_back(new SatObserver(obsv));
    }
    return;
}

void Scene::add_satellite(const OmmRecord& omm)
{
    try
    {
        satellites.emplace_back(new Satellite(omm));
        auto sat = satellites[satellites.size() - 1];
        try
        {
            sat->get_eci_position(drawTime);
        }
        catch(DecayedException e)
        {
            cout << "satellite has decayed" << endl;
            apiObj.norad_omm_request("invalid_norad");
            satellites.pop_back();
        }
    }
    catch( ... )
    {
        cout << "Satellite Error" << endl;
    }

}

void Scene::update_orbital_data()
{
    for(auto& sat : satellites)
    {
        sat->request_omm_update();
    }
}

void Scene::add_observer(double lat, double longt, std::string name)
{ 
    observers.emplace_back(new SatObserver(lat, longt, name));
}

void Scene::render_scene(Camera& camera, ImGuiIO& io, float deltaTime)
{
    vector<OmmRecord> newOmmData = apiObj.get_omm_data_queue();

    imgui(io, deltaTime);

    stars.Draw(camera);

    earth.Draw(camera, drawTime);
    sun.Draw(camera, drawTime);

    for(const auto& omm : newOmmData)
    {
        add_satellite(omm);
    }

    for (auto& sat : satellites)
    {
        sat->Draw(camera, drawTime, drawOrbits);
    }

    for (auto& obsv : observers)
    {
        obsv->Draw(camera, drawTime);
    }

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

bool Scene::get_imgui_focus_status()
{
    return imguiFocus;
}

void Scene::imgui(ImGuiIO& io, float deltaTime)
{

    imguiFocus = ImGui::IsAnyItemActive();
    static string play_pause = "Play";
    static int multiplier = 1;

    // Start the Dear ImGui frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    {
        ImGui::Begin("Satellite Manager");
        ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);

        ImGui::Separator();
        if(ImGui::Button("Reset Scene"))
        {
            multiplier = 1;
            play_pause = "Play";
            clear_scene();
        }
        ImGui::SameLine();
        if(ImGui::Button("Save Scene"))
        {
            ImGui::OpenPopup("Save Window");
        }
        ImGui::SameLine();
        if (ImGui::Button("Load Scene"))
        {
            string read_error;
            if(read_saved_scenes(savedScenes, read_error))
            {
                ImGui::OpenPopup("Load Window");
            }
            else
            {
                loadError += read_error;
                ImGui::OpenPopup("Load Scene Error");
            }
        }
        scene_error_popup("Load Scene Error", loadError);
        ImGui::Separator();


        if(ImGui::Button(play_pause.c_str()))
        {
            if(play_pause == "Play")
            {
                play_pause = "Pause";
            }
            else
            {
                play_pause = "Play";
            }
        }
        ImGui::SameLine();
        if(ImGui::Button((to_string(multiplier) + "x").c_str()))
        {
            multiplier *= 2;
            if(multiplier > 128)
            {
                multiplier = 1;
            }
        }
        //ImGui::SameLine();
        double high = 2.0;// 1 week = 168.0
        double low = 0.0;// 2 hrs is just enough to see one full orbit for most LEO sats
        if(play_pause == "Pause")
        {
            time_offset += static_cast<double>(multiplier) * static_cast<double>(deltaTime)/3600.0;
            if(time_offset > 2.0)
            {
                time_offset = 0.0;
            }
        }
        ImGui::SliderScalar("Time Slider(hrs)", ImGuiDataType_Double, &time_offset, &low, &high, "+%.5f hrs");
        drawTime = sceneTime.AddHours(time_offset);
        ImGui::Text("Date: %s", drawTime.ToString().c_str());

        ImGui::Text("Days");
        ImGui::SameLine();
        ImGui::PushID("Days-");
        if(ImGui::Button("-"))
        {
            sceneTime = sceneTime.AddDays(-1.0);
            
        }
        ImGui::PopID();
        ImGui::SameLine();
        ImGui::PushID("Days+");
        if(ImGui::Button("+"))
        {
            sceneTime = sceneTime.AddDays(1.0);
            
        }
        ImGui::PopID();
        ImGui::SameLine();
        ImGui::Text("Hours");
        ImGui::SameLine();
        ImGui::PushID("Hours-");
        if(ImGui::Button("-"))
        {
            sceneTime = sceneTime.AddHours(-1.0);
            
        }
        ImGui::PopID();
        ImGui::SameLine();
        ImGui::PushID("Hours+");
        if(ImGui::Button("+"))
        {
            sceneTime = sceneTime.AddHours(1.0);
            
        }
        ImGui::PopID();
        if(ImGui::Button("Set To Current Time"))
        {
            sceneTime = DateTime::Now();
        }
        ImGui::Separator();

        static char nameBuf[32] = "";
        static char latBuf[32] = "";
        static char longBuf[32] = "";
        ImGui::InputText("Observer Name", nameBuf, IM_ARRAYSIZE(nameBuf));
        ImGui::InputText("Latitude", latBuf, IM_ARRAYSIZE(latBuf), ImGuiInputTextFlags_CharsDecimal);
        ImGui::InputText("Longitude", longBuf, IM_ARRAYSIZE(longBuf), ImGuiInputTextFlags_CharsDecimal);
        if (ImGui::Button("Add Observer"))
        {
            bool ok = true;
            double latitude = 0.0;
            double longitude = 0.0;
            if(nameBuf[0] == '\0' || latBuf[0] == '\0' || longBuf[0] == '\0')
                ok = false;
            else
            {
                try
                {
                    latitude  = std::stod(std::string(latBuf));
                    longitude = std::stod(std::string(longBuf));
                    if (!(latitude >= -90.0 && latitude <= 90.0))
                        ok = false;
                    if (!(longitude >= -180.0 && longitude <= 180.0))
                        ok = false;
                }
                catch( ... )
                {
                    ok = false;
                }  
            }
            
            if(!ok)
            {
                ImGui::OpenPopup("Error Creating Observer");
            }
            else
            {
                add_observer(latitude, longitude, std::string(nameBuf));
                std::cout << "lat: " << std::to_string(latitude) << " long: " << std::to_string(longitude) << " name: " << std::string(nameBuf) << std::endl;
                nameBuf[0] = latBuf[0] = longBuf[0] = '\0';
            }
        }
        ImGui::Separator();

        static char noradBuf[32];
        ImGui::InputText("Norad ID", noradBuf, IM_ARRAYSIZE(noradBuf), ImGuiInputTextFlags_CharsDecimal);
        if (ImGui::Button("Add Satellite"))// Buttons return true when clicked (most widgets return true when edited/activated)
        {
            std::string norad_input = noradBuf;
            apiObj.norad_omm_request(norad_input);
            noradBuf[0] = '\0';
        }
        ImGui::Checkbox("Show orbits", &drawOrbits);
        ImGui::Separator();

        ImGui::Text("Observers");
        std::vector<int> obsv_idxs_to_remove;
        for (int i = 0; i < observers.size(); i++)
        {
            auto& obsv = observers[i];
            bool keep_obsv = true;

            std::string header_str = "Observer " + std::to_string(i);
            ImGui::PushID(i);
            if(ImGui::CollapsingHeader(obsv->get_name().c_str(), &keep_obsv))
            {
                std::string lat_str = "Latitude: " + std::to_string(obsv->latitude);
                std::string longt_str = "Longitude: " + std::to_string(obsv->longitude);
                ImGui::Text("Latitude: %f", obsv->latitude);
                ImGui::Text("Longitude: %f", obsv->longitude);

                std::vector<observableSat> obsv_sat = obsv->get_observable_sats(satellites, drawTime);
                for(int j = 0; j < obsv_sat.size(); j++)
                {
                    ImGui::PushID(j);
                    if(ImGui::TreeNode(obsv_sat[j].satName.c_str()))
                    {   
                        ImGui::Text("Azimuth(deg): %f ", Util::RadiansToDegrees(obsv_sat[j].topoCoord.azimuth));
                        ImGui::Text("Elevation(deg): %f", Util::RadiansToDegrees(obsv_sat[j].topoCoord.elevation));
                        ImGui::Text("Range(km): %f", obsv_sat[j].topoCoord.range);
                        ImGui::Text("Range rate(km/s): %f", obsv_sat[j].topoCoord.range_rate);
                        ImGui::TreePop();
                    }
                    ImGui::PopID();
                }
            }
            ImGui::PopID();
            if(keep_obsv == false)
            {
                obsv_idxs_to_remove.push_back(i);
            }
        }
        for(int i : obsv_idxs_to_remove)
        {
            observers.erase(observers.begin() + i);
        }
        ImGui::Separator();

        ImGui::Text("Satellites");
        if(ImGui::Button("Update Orbital Data"))
        {
            update_orbital_data();
            cout << "updating orbital data" << endl;
        }
        std::vector<int> sat_idxs_to_remove;
        for (int i = 0; i < satellites.size(); i++)
        {
            auto &sat = satellites[i];
            bool keep_sat = true;
            if(ImGui::CollapsingHeader(sat->get_name().c_str(), &keep_sat))
            {
                ImGui::PushID(i);
                if(ImGui::TreeNode("Orbital elements (OMM)"))
                {
                    const OmmRecord& omm = sat->sat_omm;
                    ImGui::Text("NORAD ID:      %lld", static_cast<long long>(omm.noradCatId));
                    ImGui::Text("Epoch (UTC):   %s", omm.epoch.c_str());
                    ImGui::Text("Inclination:   %.4f deg", omm.inclination);
                    ImGui::Text("RAAN:          %.4f deg", omm.raOfAscNode);
                    ImGui::Text("Eccentricity:  %.7f", omm.eccentricity);
                    ImGui::Text("Arg. perigee:  %.4f deg", omm.argOfPericenter);
                    ImGui::Text("Mean anomaly:  %.4f deg", omm.meanAnomaly);
                    ImGui::Text("Mean motion:   %.8f rev/day", omm.meanMotion);
                    ImGui::Text("B*:            %.5e", omm.bstar);
                    ImGui::TreePop();
                }
                ImGui::PopID();

                ImGui::Text("Eci coordinate:");
                glm::vec3 eci_pos = sat->get_eci_position(drawTime);
                ImGui::Text("x: %f y:%f z: %f",eci_pos.x, eci_pos.y, eci_pos.z);
                ImGui::Text("Velocity:");
                glm::vec3 sat_velo = sat->get_velocity(drawTime);
                float velo = glm::length(sat_velo);
                std::string velo_str = std::to_string(velo) + " (km/s)";
                ImGui::Text("%f (km/s)", velo);
                CoordGeodetic geoCoord = sat->get_geodetic_coord(drawTime);
                ImGui::Text("Geodetic coordinate:");
                ImGui::Text("Latitude: %f\nLongitude: %f\nAlltitude: %f km",Util::RadiansToDegrees(geoCoord.latitude), Util::RadiansToDegrees(geoCoord.longitude), geoCoord.altitude);
            }
            if(keep_sat == false)
            {
                std::cout << "removed this sat" << std::endl;
                sat_idxs_to_remove.push_back(i);
            }
        }
        for(int i : sat_idxs_to_remove)
        {
            satellites.erase(satellites.begin() + i);
        }

        vector<noradRequest> errorList = apiObj.get_error_queue();
        if(!errorList.empty())
            ImGui::OpenPopup("Norad Request Error");
        

        //pop up modals are defined here
        //------------------------------------------------
        //------------------------------------------------
        ImVec2 center = ImGui::GetMainViewport()->GetCenter();
        ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5, 0.50));
        if(ImGui::BeginPopupModal("Error Creating Observer", NULL, ImGuiWindowFlags_AlwaysAutoResize))
        {
            ImGui::Text(
            "Observer could not be created\n"
            "Make sure:\n"
            "-Latitude/Longitude are valid decimal numbers\n"
            "-Latitude in range [-90, 90].\n"
            "-Longitude in range [-180, 180].\n"
            "-A name is assigned."
            );
            if(ImGui::Button("Ok", ImVec2(120, 0)))
                ImGui::CloseCurrentPopup();

            ImGui::EndPopup();
        }

        ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5, 0.50));
        if(ImGui::BeginPopupModal("Norad Request Error", NULL, ImGuiWindowFlags_AlwaysAutoResize))
        {
            ImGui::Text("Norad ID invalid or satellite has Decayed\n");
            ImGui::Separator();

            for(auto& i : errorList)
            {
                ImGui::Text("-%s\n", i.noradID.c_str());
            }

            if(ImGui::Button("Ok", ImVec2(120, 0)))
                ImGui::CloseCurrentPopup();

            ImGui::EndPopup();
        }

        bool saveWindowClose = true;
        ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5, 0.50));
        if(ImGui::BeginPopupModal("Save Window", &saveWindowClose, ImGuiWindowFlags_AlwaysAutoResize))
        {   
            static string error_msg = "";
            static char saveNameBuf[32] = "";
            ImGui::InputText("Save Name", saveNameBuf, IM_ARRAYSIZE(saveNameBuf));
            if(ImGui::Button("Save"))
            {
                if(saveNameBuf[0] == '\0')
                {
                    error_msg += "-Scene needs a name to be saved";
                    ImGui::OpenPopup("Save Scene Error");
                }
                else
                {
                    string save_error;
                    if(save_scene(string(saveNameBuf), save_error))
                    {
                        saveNameBuf[0] = '\0';
                        ImGui::CloseCurrentPopup();
                    }
                    else
                    {
                        ImGui::OpenPopup("Save Scene Error");
                        error_msg += save_error;
                        saveNameBuf[0] = '\0';
                    }
                }
                //ImGui::CloseCurrentPopup();
            }

            scene_error_popup("Save Scene Error", error_msg);
            ImGui::EndPopup();
        }

        ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5, 0.50));
        ImGui::SetNextWindowSize(ImVec2(400,200), ImGuiCond_Appearing);
        bool unused_open = true;
        if(ImGui::BeginPopupModal("Load Window", &unused_open))
        {
            static string load_scene_error;
            bool open_load_error = false;
            for(auto& scene : savedScenes)
            {
                ImGui::PushID(scene.name.c_str());
                if(ImGui::CollapsingHeader(scene.name.c_str()))
                {
                    int num_sats = scene.sData.size();
                    int num_obsv = scene.oData.size();
                    DateTime this_time(scene.dateTicks);

                    ImGui::Text("\t%s", this_time.ToString().c_str());
                    if(ImGui::TreeNode((std::to_string(num_sats) + " Satellites").c_str()))
                    {
                        for(auto& sat : scene.sData)
                        {
                            ImGui::Text("\t%s",sat.name.c_str());
                        }
                        ImGui::TreePop();
                    }

                    if(ImGui::TreeNode((std::to_string(num_obsv) + " Observers").c_str()))
                    {
                        for(auto& obsv : scene.oData)
                        {
                            ImGui::Text("\t%s",obsv.name.c_str());
                        }
                        ImGui::TreePop();
                    }
                    
                    ImGui::SetCursorPosX(15.0);
                    if(ImGui::Button("Load"))
                    {
                        try
                        {
                            load_scene(scene);
                            ImGui::CloseCurrentPopup();
                        }
                        catch(const std::exception& e)
                        {
                            // e.g. a hand-edited save with a bad TLE
                            std::cerr << "Error loading scene: " << e.what() << "\n";
                            clear_scene();
                            load_scene_error += "-Scene \"" + scene.name + "\" could not be loaded:\n " + e.what() + "\n";
                            open_load_error = true;
                        }
                    }
                }
                ImGui::PopID();
            }
            // Opened outside PushID so the id matches the popup below.
            if(open_load_error)
            {
                ImGui::OpenPopup("Load Scene Error");
            }
            scene_error_popup("Load Scene Error", load_scene_error);
            ImGui::EndPopup();
        }
        //end of popup modal definitions
        //-----------------------------------------------------
        //-----------------------------------------------------

        //imgui end
        ImGui::End();
    }
}

// Modal that shows `error` under the popup id `popupId`; open it with
// ImGui::OpenPopup(popupId) at the same ID-stack level. "Ok" clears the message.
void scene_error_popup(const char* popupId, string& error)
{
    ImVec2 center = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5, 0.50));
    if(ImGui::BeginPopupModal(popupId, NULL, ImGuiWindowFlags_AlwaysAutoResize))
    {
        ImGui::TextUnformatted(error.c_str());
        if(ImGui::Button("Ok"))
        {
            ImGui::CloseCurrentPopup();
            error = "";
        }
        ImGui::EndPopup();
    }
}