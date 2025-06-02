#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <my_libraries/lib.h>
#include <my_libraries/circle.h>
#include <my_libraries/triangle.h>
#include <shader/shader.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <cmath>
#include <iostream>

const unsigned int SRC_WIDTH = 800;
const unsigned int SRC_HEIGHT = 600;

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
    //glad manage function pointer to opengl
    //we want to initialize it before call any opengl function
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // drawing a triangle from scratch

    float vertices[] = {
    // positions         // colors
     0.5f, -0.5f, 0.0f,  1.0f, 0.0f, 0.0f,   // bottom right
    -0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,   // bottom left
     0.0f,  0.5f, 0.0f,  0.0f, 0.0f, 1.0f    // top 
    };

    unsigned int VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // color attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3* sizeof(float)));
    glEnableVertexAttribArray(1);

    Shader rainbowShader("shaders/rainbow.vs", "shaders/rainbow.fs");


    // look at shader and triangle circle classes for how to dfine VBO, VAO 
    // also refer back to the documentation on what everything does
    /*Shader circleShader("shaders/shader2.vs", "shaders/shader2.fs");
    Shader triangleShader("shaders/shader1.vs", "shaders/shader1.fs");
    Circle myCircle(00.0f, 0.0f, 0.3f, 20);
    Triangle myTriangle(0.0f, 0.0f, 0.3f);*/

    //uncomment to draw in wirefram polygons
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    //render loop
    //-----------
    while(!glfwWindowShouldClose(window))
    {
        //input
        processInput(window);

        // rendering commands
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // draw triangles
        // use shader program
        /*circleShader.use();
        float timeValue = glfwGetTime();
        float xOffSetValue = sin(timeValue)/2;
        circleShader.setFloat("xOffset", xOffSetValue);
        circleShader.setFloat("yOffset", 0.0f);
        myCircle.Draw();

        triangleShader.use();
        float yOffSetValue = cos(timeValue)/2;
        triangleShader.setFloat("xOffset", 0.0f);
        triangleShader.setFloat("yOffset", yOffSetValue);
        myTriangle.Draw();*/

        rainbowShader.use();
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES,0, 3);
        


        //check and call evenet and then swap buffers
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    //glDeleteBuffers(1, &EBO);

    glfwTerminate();
    return 0;
}