//-------imgui includes
#include <imgui.h>
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
//-------opengl libraries
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <Eigen/Core>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <stb_image/stb_image.h>
//-------user defined libraries
#include <my_libraries/mesh.h>
#include <my_libraries/model.h>
#include <my_libraries/circle.h>
#include <my_libraries/triangle.h>
#include <my_libraries/arrow.h>
#include <my_libraries/sphere.h>
#include <my_libraries/points.h>
#include <my_libraries/TSqueue.h>
#include <my_libraries/Earth.h>
#include <shader/shader.h>
#include <camera/camera.h>
//-------std c libraries
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <cmath>
#include <ctime>
#include <thread>
#include <mutex>
//-------libsgp4 libraries 
#include <libsgp4/SGP4.h>
#include <libsgp4/Tle.h>
#include <libsgp4/DateTime.h>
#include <libsgp4/CoordTopocentric.h>
#include <libsgp4/CoordGeodetic.h>
#include <libsgp4/Observer.h>
//-------curl libraries
#include <curlpp/cURLpp.hpp>
#include <curlpp/Easy.hpp>
#include <curlpp/Options.hpp>
#include <curlpp/Exception.hpp>
//-------json library
#include <nlohmann/json.hpp>


//----------------------------------------------------------------
unsigned int SRC_WIDTH = 800;
unsigned int SRC_HEIGHT = 600;

float pointSizeValue = 0.2f;

//Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
//Dynamic_Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
Orbit_Camera camera(2.0);

bool firstMouse = true;
float lastX =  SRC_WIDTH / 2.0;
float lastY =  SRC_HEIGHT / 2.0;

float deltaTime = 0.0f;  // time between the current fram and the last frame
float lastFrame = 0.0f;  // time of the last frame
bool firstFrame = true;

//for full screen toggle logic
bool isFullscreen = false;
bool fKeyPressedLastFrame = false;
int windowed_xpos = 0;
int windowed_ypos = 0;
int windowed_width = 800;
int windowed_height = 600;

//Satellite global variables
using namespace std;
using namespace libsgp4;
using namespace curlpp::options;
using json = nlohmann::json;

const std::string iss_norad = "25544"; //norad id of the internation space station
const std::string carbon_obsv_2_norad = "40059";
const std::string cookieFile = "cookies.txt";

//thread safe data queue
TSqueue<Tle> dataQueue;

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------

//opengl functions
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *windowm);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
std::vector<PointInstance> createStars(int amount, float size_max, float radius);
void fullscreenToggle(GLFWwindow *window);


//----------api functions
void loadDotEnv(const std::string &filename);
void cookie_setup();
bool isSessionActive();
Tle get_TLE_request(const std::string &norad_id);
json norad_satcat_request(const std::string &norad_id);
json norad_gp_request(const std::string &norad_id);
json request(const std::string &url);
void norad_api_request(std::string noradID);

int main()
{
    glfwInit();
    //sets the opengl verion we want to use. in this case 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(SRC_WIDTH, SRC_HEIGHT, "Sat Tracker", NULL, NULL);
    if (window == NULL)
    { 
        std::cout << "Faied to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    //GLFWmonitor* monitor = glfwGetPrimaryMonitor();//glfwGetWindowMonitor(window);

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    if (typeid(camera) == typeid(Dynamic_Camera))
    {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }

    //glad manage function pointer to opengl
    //we want to initialize it before call any opengl function
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    //imgui set up
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
    float main_scale = ImGui_ImplGlfw_GetContentScaleForMonitor(glfwGetPrimaryMonitor()); // Valid on GLFW 3.3+ only
    style.ScaleAllSizes(main_scale);        // Bake a fixed style scale. (until we have a solution for dynamic style scaling, changing this requires resetting Style + calling this again)
    style.FontScaleDpi = main_scale;        // Set initial font scale. (using io.ConfigDpiScaleFonts=true makes this unnecessary. We leave both here for documentation purpose)

    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");


//----------------------------------------------------------------------------
    // setttign the pojreciton matrix of the camera object
    camera.setProjectionMat(SRC_WIDTH, SRC_HEIGHT);
    // using sharder program
    
    //-------------------------uncomment to draw in wirefram polygons
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    DateTime sceneTime = DateTime::Now();
    bool draw_orbits = true;
    glm::vec3 white = glm::vec3(1.0, 1.0, 1.0 );
    Points stars(createStars(8000, 2.0f, 750.0f), white);

    Earth earth(sceneTime);
    Sun sun(sceneTime);

    //make sure we have a current cookie
    cookie_setup();
    //vector containing all the satellites
    std::vector<std::unique_ptr<Satellite>> satellites;
    std::vector<std::unique_ptr<SatObserver>> observers;

    //render loop 
    //-----------
    while(!glfwWindowShouldClose(window))
    {
        //std::cout << glm::length(get_sun_position()) << std::endl;
        // per fram time logic
        if (firstFrame)
        {
            //float currentFrame = static_cast<float>(glfwGetTime());
            deltaTime = 0.0f;
            lastFrame = 0.0f;
            firstFrame = false;
        }
        else
        {
            float currentFrame = static_cast<float>(glfwGetTime());
            deltaTime = currentFrame - lastFrame;
            lastFrame = currentFrame;
        }
        while (!dataQueue.empty()) 
        {
            Tle data = dataQueue.pop();
            satellites.emplace_back(new Satellite(data, sceneTime));
        }
        //input
        processInput(window);
        double time_offset;

        // Start the Dear ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        {
            double high = 2.0;
            // 1 week = 168.0
            // 2 hrs is just enough to see one full orbit for most LEO sats
            double low = 0.0;

            ImGui::Begin("Satellite Manager");
            ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);

            ImGui::SliderScalar("Time Slider(hrs)", ImGuiDataType_Double, &time_offset, &low, &high, "+%.5f hrs");            // Edit 1 float using a slider from 0.0f to 1.0f
            ImGui::Text("Date: %s", DateTime::Now().AddHours(time_offset).ToString().c_str());

            static char latBuf[32];
            static char longBuf[32];

            ImGui::InputText("Latitude", latBuf, IM_ARRAYSIZE(latBuf), ImGuiInputTextFlags_CharsDecimal);
            ImGui::InputText("Longitude", longBuf, IM_ARRAYSIZE(longBuf), ImGuiInputTextFlags_CharsDecimal);
            //ImGui::SameLine();
            if (ImGui::Button("Add Observer"))
            {
                std::string latitude_str = latBuf;
                double latitude = std::stod(latitude_str);
                std::string longitude_str = longBuf;
                double longitude = std::stod(longitude_str);
                observers.emplace_back(new SatObserver(latitude, longitude));
                latBuf[0] = '\0';
                longBuf[0] = '\0';
                std::cout << "lat: " << std::to_string(latitude) << " long: " << std::to_string(longitude) << std::endl;
            }
            
            ImGui::Dummy(ImVec2(20,20));

            static char noradBuf[32];
            ImGui::InputText("Norad ID", noradBuf, IM_ARRAYSIZE(noradBuf), ImGuiInputTextFlags_CharsDecimal);
            if (ImGui::Button("Add Satellite"))                            // Buttons return true when clicked (most widgets return true when edited/activated)
            {
                std::string norad_input = noradBuf;
                thread t(norad_api_request, norad_input);
                t.detach();
                noradBuf[0] = '\0';
            }
            ImGui::Checkbox("Show orbits", &draw_orbits);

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
                    ImGui::Text(lat_str.c_str());
                    ImGui::Text(longt_str.c_str());

                    std::vector<observableSat> obsv_sat = obsv->get_observable_sats(&satellites);
                    for(int j = 0; j < obsv_sat.size(); j++)
                    {
                        ImGui::PushID(j);
                        if(ImGui::TreeNode(obsv_sat[j].sat_name.c_str()))
                        {   
                            std::string azimuth = "Azimuth(deg): " + std::to_string(Util::RadiansToDegrees(obsv_sat[j].topoCoord.azimuth));
                            ImGui::Text(azimuth.c_str());
                            std::string elevation = "Elevation(deg): " + std::to_string(Util::RadiansToDegrees(obsv_sat[j].topoCoord.elevation));
                            ImGui::Text(elevation.c_str());
                            std::string range = "Range(km): " + std::to_string(obsv_sat[j].topoCoord.range);
                            ImGui::Text(range.c_str());
                            std::string range_rate = "Range rate(km/s): " + std::to_string(obsv_sat[j].topoCoord.range_rate);
                            ImGui::Text(range_rate.c_str());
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

            std::vector<int> sat_idxs_to_remove;
            for (int i = 0; i < satellites.size(); i++)
            {
                auto &sat = satellites[i];
                bool keep_sat = true;
                if(ImGui::CollapsingHeader(sat->sat_tle.Name().c_str(),&keep_sat))
                {
                    ImGui::PushID(i);
                    if(ImGui::TreeNode("Tle"))
                    {
                        //ImGui::Text("Satellite TLE:");
                        ImGui::Text(sat->sat_tle.ToString().c_str());
                        ImGui::TreePop();
                    }
                    ImGui::PopID();
                    //
                    ImGui::Text("Eci coordinate:");
                    glm::vec3 eci_pos = sat->get_eci_position();
                    std::string coord_str = "x: " + std::to_string(eci_pos.x) + " y: " + std::to_string(eci_pos.y) + " z: "+ std::to_string(eci_pos.z);
                    ImGui::Text(coord_str.c_str());
                    ImGui::Text("Velocity:");
                    glm::vec3 sat_velo = sat->get_velocity();
                    float velo = glm::length(sat_velo);
                    std::string velo_str = std::to_string(velo) + " (km/s)";
                    ImGui::Text(velo_str.c_str());
                    CoordGeodetic geoCoord = sat->get_geodetic_coord();
                    ImGui::Text("Geodetic coordinate:");
                    std::string geoCoordStr = "Latitude:  " + std::to_string(Util::RadiansToDegrees(geoCoord.latitude))
                    + "\nLongitude: " + std::to_string(Util::RadiansToDegrees(geoCoord.longitude))
                    + "\nAlltitude: " + std::to_string(geoCoord.altitude) + " km";
                    ImGui::Text(geoCoordStr.c_str());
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
        

        // rendering commands
        glEnable(GL_DEPTH_TEST);   
        glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        for (auto& sat : satellites)
        {
            sat->Draw(&camera, time_offset, draw_orbits);
        }

        for (auto& obsv : observers)
        {
            obsv->Draw(&camera, time_offset);
        }

        stars.Draw(&camera);

        // Drawing Earth and sun
        earth.Draw(&camera, time_offset);
        sun.Draw(&camera, time_offset);

        // Rendering
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Cleanup
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}


void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
    camera.setProjectionMat(width, height);
}

void fullscreenToggle(GLFWwindow *window)
{
    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);
    if(isFullscreen)
    {
        isFullscreen = false;
        // Restore previous window position and size
        glfwSetWindowMonitor(window, NULL,
                             windowed_xpos, windowed_ypos,
                             windowed_width, windowed_height,
                             GLFW_DONT_CARE);
    }else
    {
        isFullscreen = true;

        // Save window position and size before switching
        glfwGetWindowPos(window, &windowed_xpos, &windowed_ypos);
        glfwGetWindowSize(window, &windowed_width, &windowed_height);

        glfwSetWindowMonitor(window, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
    }
}


void processInput(GLFWwindow *window)
{
    //closes the window when the escape key is pressed
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);
    }

    // fullscreen window toggle
    bool fKeyPressed = glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS;
    if (fKeyPressed && !fKeyPressedLastFrame)
    {
        fullscreenToggle(window);
    }
    fKeyPressedLastFrame = fKeyPressed;

    // implements wasd to move camera around
    //const float cameraSpeed = 2.5f * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    {
        camera.ProcessKeyboard(FORWARD, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    {
        camera.ProcessKeyboard(BACKWARD, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        camera.ProcessKeyboard(LEFT, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    {
        camera.ProcessKeyboard(RIGHT, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
    {
        camera.ProcessKeyboard(UP, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
    {
        camera.ProcessKeyboard(DOWN, deltaTime);
    }
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }
  
    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; 
    lastX = xpos;
    lastY = ypos;

    float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    if (typeid(camera) == typeid(Dynamic_Camera))
    {
        camera.ProcessMouseMovement(xoffset, yoffset);
    }
}  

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

//--------------------------------------------------------------------
void loadDotEnv(const std::string& filename)
{
    std::ifstream envFile(filename);
    if (!envFile.is_open()) {
        std::cerr << "Could not open " << filename << std::endl;
        return;
    }

    std::string line;
    while (std::getline(envFile, line)) {
        // Ignore comments and empty lines
        if (line.empty() || line[0] == '#') continue;

        std::istringstream lineStream(line);
        std::string key, value;

        if (std::getline(lineStream, key, '=') && std::getline(lineStream, value)) {
            // Trim whitespace (optional, can add more robust trimming if needed)
            while (!key.empty() && isspace(key.back())) key.pop_back();
            while (!value.empty() && isspace(value.front())) value.erase(value.begin());

            setenv(key.c_str(), value.c_str(), 1);  // POSIX: Linux/macOS
        }
    }
}

void cookie_setup()
{
    if(isSessionActive())
    {
        return;
    }
    loadDotEnv(".env");

    const std::string loginUrl = "https://www.space-track.org/ajaxauth/login";
    const std::string username = std::getenv("USERNAME");
    const std::string password = std::getenv("PASSWORD");

    const std::string postFields = "identity=" + username + "&password=" + password;
    try
    {
        curlpp::Cleanup cleanup;

        // Our request to be sent.
        curlpp::Easy request;
        // Set the URL.
        request.setOpt<curlpp::options::Url>(loginUrl);
        request.setOpt<curlpp::options::PostFields>(postFields);
        request.setOpt<curlpp::options::PostFieldSize>(postFields.length());

        // Save the session cookie to a file
        request.setOpt<curlpp::options::CookieFile>(""); // Needed to enable cookie engine
        request.setOpt<curlpp::options::CookieJar>("cookies.txt");

        // Send request and get a result.
        // By default the result goes to standard output.
        request.perform();

        std::cout << "Login completed and cookies saved to cookies.txt" << std::endl;
    }
    catch(curlpp::RuntimeError & e)
    {
        std::cout << e.what() << std::endl;
    }
    catch(curlpp::LogicError & e)
    {
        std::cout << e.what() << std::endl;
    }
}


json norad_gp_request(const std::string &norad_id)
{
    const std::string requestUrl = "https://www.space-track.org/basicspacedata/query/class/gp/NORAD_CAT_ID/" + norad_id + "/";
    return request(requestUrl);
}

json norad_satcat_request(const std::string &norad_id)
{
    const std::string requestUrl = "https://www.space-track.org/basicspacedata/query/class/satcat/NORAD_CAT_ID/" + norad_id + "/";
    return request(requestUrl);
}

Tle get_TLE_request(const std::string &norad_id)
{
    const std::string requestUrl = "https://www.space-track.org/basicspacedata/query/class/gp/NORAD_CAT_ID/" + norad_id + "/";
    json response = request(requestUrl);
    Tle tle(response[0]["TLE_LINE0"],response[0]["TLE_LINE1"],response[0]["TLE_LINE2"]);
    return tle;
}

json request(const std::string &requestUrl)
{
    std::ostringstream responseStream;
    try
    {
        //cleanup 
        curlpp::Cleanup cleanup;
        // Our request to be sent.
        curlpp::Easy request;
        //set stream for data to be written to
        request.setOpt(curlpp::options::WriteStream(&responseStream));
        // Set the URL.
        request.setOpt<curlpp::options::Url>(requestUrl);
        request.setOpt<curlpp::options::CookieFile>("cookies.txt");
        request.perform();
        std::cout << "Successful request " << std::endl;
        return json::parse(responseStream.str());
    }
    catch(curlpp::RuntimeError & e)
    {
        std::cout << e.what() << std::endl;
    }
    catch(curlpp::LogicError & e)
    {
        std::cout << e.what() << std::endl;
    }
}

bool isSessionActive()
{
    std::ifstream file(cookieFile);
    if (!file.is_open())
    {
        std::cerr << "Could not open " << cookieFile << ". Assuming no active session." << std::endl;
        return false;
    }

    std::string line;
    time_t currentTime = std::time(nullptr);

    while (std::getline(file, line))
    {
        if (line.empty() || (line[0] == '#' && line[1] == ' '))
            continue; // Skip comments and empty lines

        std::istringstream iss(line);
        std::string domain, includeSubdomains, path, secure, expiryStr, name, value;

        iss >> domain >> includeSubdomains >> path >> secure >> expiryStr >> name >> value;

        if (name == "chocolatechip")
        {
            long expiry = std::stol(expiryStr);

            if (expiry == 0)
            {
                std::cout << "chocolatechip cookie is a session cookie with no expiry. Assuming active session." << std::endl;
                return true; // Session cookie (valid until browser/session close)
            }

            if (expiry > currentTime)
            {
                std::cout << "Found valid chocolatechip cookie. Session is active." << std::endl;
                return true; // Active session found
            }
            else
            {
                std::cout << "chocolatechip cookie expired." << std::endl;
                return false; // Expired session
            }
        }
    }

    std::cout << "No chocolatechip cookie found in " << cookieFile << std::endl;
    return false; // No chocolatechip cookie found
}

void norad_api_request(std::string noradID)
{
    dataQueue.push(get_TLE_request(noradID));
}