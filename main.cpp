#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <my_libraries/lib.h>
#include <my_libraries/circle.h>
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

    //glViewport(0, 0, 800, 600);

//--------------drawing the triangle----------

    //----------------vertex input--------------------
    //2 triangles
    //float firstTriangle[] = {
    //    -0.9f, -0.5f, 0.0f,  // left 
    //    -0.0f, -0.5f, 0.0f,  // right
    //    -0.45f, 0.5f, 0.0f,  // top 
    //};
    
    /*float myTriangle[] = { //raindbow triangle
        // positions        //colors
       -0.5f, -0.5f, 0.0f,  1.0f, 0.0f, 0.0f,      // left
        0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,      // right
        0.0f,  0.5f, 0.0f,  0.0f, 0.0f, 1.0f       // top 
    };*
    
    //rectangle 2
    float vertices[] = {
        0.5f,  0.5f, 0.0f,
        0.5f, -0.5f, 0.0f,
       -0.5f, -0.5f, 0.0f,
       -0.5f,  0.5f, 0.0f
    };

    unsigned int indices[] = {
        0, 1, 3, 
        1, 2, 3
    };*/

    //unsigned int VBO, VAO;//, EBO; //vertex buffer object
    //glGenVertexArrays(1, &VAO);
    //glGenBuffers(1, &VBO);

    //glBindVertexArray(VAO);
    //glBindBuffer(GL_ARRAY_BUFFER, VBO);
    //glBufferData(GL_ARRAY_BUFFER, circle_vec.size() * sizeof(float), circle_vec.data(), GL_STATIC_DRAW);
    /* that 4th parameter how the gpu will manage the given data
    * GL_STREAM_DRAW: set only once and use by gpu only a few time
    * GL_STATIC_DRAW: the data is set only once and used many times
    * GL_DYNAMIC_DRAW: the data is chnaged a lot and used mnay times
    */
    //glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    //glEnableVertexAttribArray(0);

    //glVertexAttribPointer(1 , 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)(3*sizeof(float)));
    //glEnableVertexAttribArray(1);

    //glGenBuffers(1, &EBO);
    //glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    //glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
   

    //--------------linking vertex attributes-----------------
    //this is now done on lines 117-131

    //in the verticies array. items are stored sequentially
    //in the array. you must tell gl how to handle the vertices

    //---------------------------------------------------------

    //Shader ourShader1("shaders/shader.vs", "shaders/shader1.fs");
    Shader ourShader("shaders/shader.vs", "shaders/shader2.fs");
    Circle myCircle(0.0f, 0.0f, 0.2f, 20);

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
        ourShader.use();

        // object will now move in a circular motion
        float timeValue = glfwGetTime();
        float xOffSetValue = sin(timeValue)/2;
        float yOffSetValue = cos(timeValue)/2;
        ourShader.setFloat("xOffset", xOffSetValue);
        ourShader.setFloat("yOffset", yOffSetValue);

        //glBindVertexArray(VAO);
        //glDrawArrays(GL_TRIANGLE_FAN, 0, steps*3);
        myCircle.Draw();

        //check and call evenet and then swap buffers
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    //glDeleteVertexArrays(1, &VAO);
    //glDeleteBuffers(1, &VBO);
    //glDeleteBuffers(1, &EBO);

    glfwTerminate();
    return 0;
}