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
#include <shader/shader.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <stb_image/stb_image.h>
#include <camera/camera.h>

#include <cmath>
#include <iostream>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);

const unsigned int SRC_WIDTH = 800;
const unsigned int SRC_HEIGHT = 600;

float mixValue = 0.2f;

//Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
Dynamic_Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));

bool firstMouse = true;
float lastX =  SRC_WIDTH / 2.0;
float lastY =  SRC_HEIGHT / 2.0;

float deltaTime = 0.0f;  // time between the current fram and the last frame
float lastFrame = 0.0f;  // time of the last frame

bool firstFrame = true;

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
    // drawing a triangle from scratch

    float vertices[] = {
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, //shared
     0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f, //shared
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,

    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, //shared
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 1.0f, //shared
    -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,

    -0.5f,  0.5f,  0.5f,  1.0f, 0.0f, //shared 
    -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f, //shared
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

     0.5f,  0.5f,  0.5f,  1.0f, 0.0f, //shared 
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 1.0f, //shared
     0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f, //shared
     0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f, //shared
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, //shared
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f, //shared
    -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
    };

    unsigned int indices[] = {
        0, 1, 2,
        0, 2, 3,

        4, 5, 6,
        4, 6, 7,

        8, 9, 10,
        8, 10, 11,

        12, 13, 14,
        12, 14, 15,

        16, 17, 18,
        16, 18, 19,

        20, 21, 22,
        20, 22, 23
    };

    unsigned int VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    // object  1
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // color attribute
    //glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3* sizeof(float)));
    //glEnableVertexAttribArray(1);
    // texture attribute
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // ---------------------- Texture generation

    unsigned int texture1; 
    glGenTextures(1, &texture1);
    glBindTexture(GL_TEXTURE_2D, texture1);
     // set the texture wrapping parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);	// set texture wrapping to GL_REPEAT (default wrapping method)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    // set texture filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, nrChannels;
    stbi_set_flip_vertically_on_load(true); // tell stb_image.h to flip loaded texture's on the y-axis.
    unsigned char *data = stbi_load("resources/textures/container.jpg", &width, &height, &nrChannels, 0);
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cout << "Failed to load texture" << std::endl;
    }
    stbi_image_free(data);

    unsigned int texture2;
    glGenTextures(1, &texture2);
    glBindTexture(GL_TEXTURE_2D, texture2);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	// set texture wrapping to GL_REPEAT (default wrapping method)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // set texture filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    data = stbi_load("resources/textures/awesomeface.png", &width, &height, &nrChannels, 0);
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cout << "Failed to load texture" << std::endl;
    }

    stbi_image_free(data);

    // look at shader and triangle circle classes for how to dfine VBO, VAO 
    // also refer back to the documentation on what everything does
    /*Shader circleShader("shaders/shader2.vs", "shaders/shader2.fs");
    Shader triangleShader("shaders/shader1.vs", "shaders/shader1.fs");
    Circle myCircle(00.0f, 0.0f, 0.3f, 20);
    Triangle myTriangle(0.0f, 0.0f, 0.3f);*/

    

    // using sharder program
    Shader rainbowShader1("resources/shaders/rainbow.vs", "resources/shaders/rainbow.fs");
    rainbowShader1.use();
    glUniform1i(glGetUniformLocation(rainbowShader1.ID, "texture1"), 0);
    rainbowShader1.setInt("texture2", 1);

    // setting up transformations (trans 2 is done in the render loop line: 207)
    // trans 1
    // scales container by 0.5 and rotates it 90 degrees around the z-axis
    //glm::mat4 trans = glm::mat4(1.0f);
    //trans = glm::rotate(trans, glm::radians(90.0f), glm::vec3(0.0, 0.0, 1.0));
    //trans = glm::scale(trans, glm::vec3(0.5, 0.5, 0.5));

    glm::vec3 cubePositions[] = {
        glm::vec3( 0.0f,  1.0f,  0.0f), 
    };

    float velocity = 0.0f;
    float acceleration = 9.81;

    //-------------------------uncomment to draw in wirefram polygons
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    //Arrow arrow(1.0, glm::vec3(0.0, 0.0, 0.0), glm::vec3(0.0, -1.0, 0.0));
    Sphere sphere;//(1.0f, glm::vec3(0.0f, 0.0f, 0.0f));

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
        glClearColor(0.0f, 0.0f, 0.8f, 0.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // setting the texture
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture1);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, texture2);

        // use shader
        rainbowShader1.use();

        // defining the view/camera matrix
        glm::mat4 view;// = glm::mat4(1.0f);
        view = camera.GetViewMatrix();
        
        // defining the porjection matrix
        glm::mat4 projection;
        projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);
        //projection = glm::ortho(0.0f, 800.0f, 0.0f, 600.0f, 0.1f, 100.0f);

        // setting view and projection uniforms
        // view
        rainbowShader1.setMat4("view", view);
        // projection
        rainbowShader1.setMat4("projection", projection);
        // setting mixValue uniform
        rainbowShader1.setFloat("mixValue", mixValue);

        // drawing elements

        GLuint sphere_VAO = sphere.GetMesh().GetVAO();

        glm::mat4 model = sphere.GetModelMatrix();
        rainbowShader1.setMat4("model", model);
        
        glBindVertexArray(sphere_VAO);
        
        glDrawElements(GL_TRIANGLES, 2*sphere.GetMesh().GetNumEdges(), GL_UNSIGNED_INT, 0);

        /*
        for(unsigned int i = 0; i < 1;  i++)
        {
            if(cubePositions[i].y < -10.0f ){
                cubePositions[i].y = 1.0f;
                velocity = 0.0f;
            }

            float delta_pos = velocity*deltaTime;
            velocity = velocity + deltaTime*acceleration;
            cubePositions[i].y -= delta_pos;

            //std::cout << "v: " << velocity << " delta_pos: " << delta_pos << std::endl; 

            //float scale = 2*abs(sin(glfwGetTime()));
            glm::vec3 scale = glm::vec3(0.5);

            //doing translation on each cube
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, cubePositions[i]);

            arrow.position_update(cubePositions[i]);
            sphere.position_update(glm::vec3(0.0f));
            float angle = 20.0f; 

            //model = glm::rotate(model, (float)glfwGetTime() * glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
            model = glm::scale(model,scale);

            rainbowShader1.setMat4("model",model);
            //glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
        }

        glm::vec3 position = glm::vec3(0.0, 0.0, 0.0);
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, position);

        arrow.Draw(view, projection);

        sphere.Draw(view, projection);*/
        
        //check and call event and then swap buffers
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);

    glfwTerminate();
    return 0;
}


void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window)
{
    //closes the window when the escape key is pressed
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);
    }

    // adjsuts the miz value when up and down are pressed on the arrow keys
    if(glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS){
        mixValue += 0.01;
        if(mixValue > 1.0f){
            mixValue = 1.0f;
        }
        
    }

    if(glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS){
        mixValue -= 0.01;
        if(mixValue < 0.0f){
            mixValue = 0.0f;
        }
    }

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