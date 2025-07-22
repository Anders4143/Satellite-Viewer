#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <Eigen/Core>
#include <my_libraries/mesh.h>
#include <my_libraries/model.h>
//#include <my_libraries/lib.h>
#include <my_libraries/circle.h>
#include <my_libraries/triangle.h>
#include <my_libraries/arrow.h>
#include <my_libraries/sphere.h>
#include <my_libraries/points.h>
#include <shader/shader.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <stb_image/stb_image.h>
#include <camera/camera.h>

#include <cmath>
#include <iostream>

unsigned int SRC_WIDTH = 800;
unsigned int SRC_HEIGHT = 600;

float pointSizeValue = 0.2f;

//Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
Dynamic_Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));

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


/*struct PointInstance {
    glm::vec3 pos;   // Center of the point
    float size;      // Size of the point (scale factor)
};*/

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *windowm);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
std::vector<PointInstance> createStars(int amount, float size_max, float radius);
void fullscreenToggle(GLFWwindow *window);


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
    //Users/andersryan/Desktop/OpenGL/Set_UP/resources/textures/earthmap1k.jpg
    unsigned char *data = stbi_load("resources/textures/earthmap1k.jpg", &width, &height, &nrChannels, 0);
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else{
        std::cout << "Failed to load texture" << std::endl;
    }
    stbi_image_free(data);


//----------------------------------------------------------------------------
    // setttign the pojreciton matrix of the camera object
    camera.setProjectionMat(SRC_WIDTH, SRC_HEIGHT);
    // using sharder program
    Shader sphereShader("resources/shaders/sphere.vs", "resources/shaders/sphere.fs");
    
    //-------------------------uncomment to draw in wirefram polygons
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    Points stars(createStars(4000, 2.5f, 750.0f), glm::vec3(1.0, 1.0, 1.0));

    glm::vec3 light_position = glm::vec3(8.0, 0.0, 0.0);
    glm::vec3 light_color = glm::vec3(1.0, 1.0, 1.0);
    Points light({light_position, 1.0}, light_color);
    //Points Sattelites(createStars(200, 0.1f, 1.1f), glm::vec3(1.0, 1.0, 0.0));
    Sphere sphere;//(1.0f, glm::vec3(0.0f, 0.0f, 0.0f));
    glm::vec3 sphere_color = glm::vec3(0.0, 0.8, 0.6);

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
        //projection = glm::perspective(glm::radians(45.0f), static_cast<float>(SRC_WIDTH) / static_cast<float>(SRC_HEIGHT), 0.1f, 100.0f);
        //projection = glm::ortho(0.0f, 800.0f, 0.0f, 600.0f, 0.1f, 100.0f);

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
        GLuint sphereVAO = sphere.GetMesh().GetVAO();
        glm::mat4 model = sphere.GetModelMatrix();
        sphereShader.setMat4("model", model);
        glBindTexture(GL_TEXTURE_2D, texture);
        glBindVertexArray(sphereVAO);
        glDrawElements(GL_TRIANGLES, 2*sphere.GetMesh().GetNumEdges(), GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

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