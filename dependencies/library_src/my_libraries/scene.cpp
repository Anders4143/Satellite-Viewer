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

void Scene::add_satellite(Tle tle)
{
    satellites.emplace_back(new Satellite(tle));
}

void Scene::add_observer(double lat, double longt)
{ 
    observers.emplace_back(new SatObserver(lat, longt));
}

void Scene::render_scene(Camera& camera, ImGuiIO& io)
{
    vector<Tle> newTleData = apiObj.get_tle_data_queue();

    imgui(io);

    for(auto tle : newTleData)
    {
        add_satellite(tle);
    }

    for (auto& sat : satellites)
    {
        sat->Draw(camera, drawTime, drawOrbits);
    }

    for (auto& obsv : observers)
    {
        obsv->Draw(camera, drawTime);
    }

    stars.Draw(camera);

    earth.Draw(camera, drawTime);
    sun.Draw(camera, drawTime);

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void Scene::imgui(ImGuiIO& io)
{
    //double time_offset = 0.0;
    // Start the Dear ImGui frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    {
        ImGui::Begin("Satellite Manager");
        ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);

        double high = 2.0;// 1 week = 168.0
        double low = 0.0;// 2 hrs is just enough to see one full orbit for most LEO sats
        ImGui::SliderScalar("Time Slider(hrs)", ImGuiDataType_Double, &time_offset, &low, &high, "+%.5f hrs");
        drawTime = sceneTime.AddHours(time_offset);
        ImGui::Text("Date: %s", drawTime.ToString().c_str());


        static char latBuf[32];
        static char longBuf[32];
        ImGui::InputText("Latitude", latBuf, IM_ARRAYSIZE(latBuf), ImGuiInputTextFlags_CharsDecimal);
        ImGui::InputText("Longitude", longBuf, IM_ARRAYSIZE(longBuf), ImGuiInputTextFlags_CharsDecimal);
        if (ImGui::Button("Add Observer"))
        {
            std::string latitude_str = latBuf;
            std::string longitude_str = longBuf;
            double latitude = std::stod(latitude_str);
            double longitude = std::stod(longitude_str);

            add_observer(latitude, longitude);

            latBuf[0] = '\0';
            longBuf[0] = '\0';
            std::cout << "lat: " << std::to_string(latitude) << " long: " << std::to_string(longitude) << std::endl;
        }
        
        ImGui::Dummy(ImVec2(20,20));
        static char noradBuf[32];
        ImGui::InputText("Norad ID", noradBuf, IM_ARRAYSIZE(noradBuf), ImGuiInputTextFlags_CharsDecimal);
        if (ImGui::Button("Add Satellite"))// Buttons return true when clicked (most widgets return true when edited/activated)
        {
            std::string norad_input = noradBuf;
            apiObj.norad_tle_request(norad_input);
            noradBuf[0] = '\0';
        }
        ImGui::Checkbox("Show orbits", &drawOrbits);

        ImGui::Dummy(ImVec2(20,20));
        ImGui::Text("Observers");
        std::vector<int> obsv_idxs_to_remove;
        for (int i = 0; i < observers.size(); i++)
        {
            auto& obsv = observers[i];
            bool keep_obsv = true;

            std::string header_str = "Observer " + std::to_string(i);
            ImGui::PushID(i);
            if(ImGui::CollapsingHeader(header_str.c_str(), &keep_obsv))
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

        ImGui::Dummy(ImVec2(20,20));
        ImGui::Text("Satellites");
        std::vector<int> sat_idxs_to_remove;
        for (int i = 0; i < satellites.size(); i++)
        {
            auto &sat = satellites[i];
            bool keep_sat = true;
            if(ImGui::CollapsingHeader(sat->sat_tle.Name().c_str(), &keep_sat))
            {
                ImGui::PushID(i);
                if(ImGui::TreeNode("Tle"))
                {
                    //ImGui::Text("Satellite TLE:");
                    ImGui::Text("%s", sat->sat_tle.ToString().c_str());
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
        ImGui::End();
    }
}