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
Dynamic_Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));

bool app_running = true;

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

//-------------sat functions
double GMST(double jd);
void ECItoECEF(glm::vec3 eci, double jd, glm::vec3 &ecef);
//void TLE_data(json api_response);
//----------api functions
void loadDotEnv(const std::string &filename);
void cookie_setup();
bool isSessionActive();
Tle get_TLE_request(const std::string &norad_id);
json norad_satcat_request(const std::string &norad_id);
json norad_gp_request(const std::string &norad_id);
json request(const std::string &url);
void get_user_input();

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

    GLFWwindow* window = glfwCreateWindow(SRC_WIDTH, SRC_HEIGHT, "LearnOpenGL", NULL, NULL);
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

//----------------------------------------------------------------------------
    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE); // Optional: prevent seam at poles
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, nrChannels;
    unsigned char *data = stbi_load("resources/textures/EarthTexture.png", &width, &height, &nrChannels, 0);
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else{
        std::cout << "Failed to load texture" << std::endl;
    }
    stbi_image_free(data);

    unsigned int texture2;
    glGenTextures(1, &texture2);
    glBindTexture(GL_TEXTURE_2D, texture2);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE); // Optional: prevent seam at poles
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    unsigned char* data2 = stbi_load("resources/textures/8k_earth_nightmap.jpg", &width, &height, &nrChannels, 0);
    if (data2)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data2);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else{
        std::cout << "Failed to load texture" << std::endl;
    }
    stbi_image_free(data2);

    unsigned int texture3;
    glGenTextures(1, &texture3);
    glBindTexture(GL_TEXTURE_2D, texture3);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE); // Optional: prevent seam at poles
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    unsigned char* data3 = stbi_load("resources/textures/8k_earth_clouds.jpg", &width, &height, &nrChannels, 0);
    if (data3)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data2);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else{
        std::cout << "Failed to load texture" << std::endl;
    }
    stbi_image_free(data3);
//----------------------------------------------------------------------------
    // setttign the pojreciton matrix of the camera object
    camera.setProjectionMat(SRC_WIDTH, SRC_HEIGHT);
    // using sharder program
    Shader sphereShader("resources/shaders/sphere.vs", "resources/shaders/sphere.fs");
    
    //-------------------------uncomment to draw in wirefram polygons
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glm::vec3 white = glm::vec3(1.0, 1.0, 1.0 );
    Points stars(createStars(4000, 2.0f, 750.0f), white);

    glm::vec3 light_position = glm::vec3(8.0, 0.0, 0.0);
    glm::vec3 light_color = glm::vec3(1.0, 1.0, 1.0);
    Points light({light_position, 1.0}, light_color);
    //Points Sattelites(createStars(200, 0.1f, 1.1f), glm::vec3(1.0, 1.0, 0.0));
    Sphere earth;//(1.0f, glm::vec3(0.0f, 0.0f, 0.0f));
    glm::vec3 sphere_color = glm::vec3(0.0, 0.8, 0.6);

    //make sure we have a current cookie
    cookie_setup();
    
    //thread to take noradid and make api request
    //Tle issData = get_TLE_request(iss_norad);
    //Tle carbonObsvData = get_TLE_request(carbon_obsv_2_norad);
    //Satellite iss_sat(issData);
    //Satellite carbon_sat(carbonObsvData);
    std::vector<std::unique_ptr<Satellite>> satellites;
    std::thread t1(get_user_input);

    Points pos_x({glm::vec3(1.1,0.0,0.0), 0.2}, white);
    Points pos_y({glm::vec3(0.0,1.1,0.0), 0.2}, glm::vec3(1.0, 0.0, 0.0));
    Points pos_z({glm::vec3(0.0,0.0,1.1), 0.2}, glm::vec3(0.0, 1.0, 0.0));
    //render loop 
    //-----------
    while(!glfwWindowShouldClose(window))
    {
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
            satellites.emplace_back(new Satellite(data));
        }

        //input
        processInput(window);

        // rendering commands
        glEnable(GL_DEPTH_TEST);   
        glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // seting up mvp matrix to pass to shaders
        glm::mat4 view;// = glm::mat4(1.0f);
        view = camera.GetViewMatrix();
        glm::mat4 projection = camera.getProjectionMat();

        for (auto& sat : satellites)
        {
            sat->Draw(&camera);
        }

        //pos_x.Draw(&camera);
        //pos_y.Draw(&camera);
        //pos_z.Draw(&camera);

        stars.Draw(&camera);

        light.Draw(&camera);

        // Drawing Sphere
        sphereShader.use();
        sphereShader.setMat4("view", view);
        sphereShader.setMat4("projection", projection);
        sphereShader.setVec3("objectColor",sphere_color);
        sphereShader.setVec3("lightColor", light_color);
        sphereShader.setVec3("lightPos", light_position);
        sphereShader.setVec3("viewPos", camera.Position);
        sphereShader.setInt("dayTexture",0);
        sphereShader.setInt("nightTexture",1);
        sphereShader.setInt("cloudTexture",2);
        sphereShader.setFloat("time",glfwGetTime());
        GLuint earthVAO = earth.GetMesh().GetVAO();
        glm::mat4 model = earth.GetModelMatrix();
        model = glm::rotate(model, glm::radians(180.0f), glm::vec3(0.0, 1.0, 0.0));
        sphereShader.setMat4("model", model);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, texture2);
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, texture3);
        glBindVertexArray(earthVAO);
        glDrawElements(GL_TRIANGLES, 2*earth.GetMesh().GetNumEdges(), GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    app_running = false;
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

    camera.ProcessMouseMovement(xoffset, yoffset);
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

void get_user_input()
{
    while (app_running) {
        std::string noradID;
        std::cout << "Enter NORAD ID: ";
        std::cin >> noradID;

        dataQueue.push(get_TLE_request(noradID));
    }
}