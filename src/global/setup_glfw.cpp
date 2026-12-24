#include "setup_glfw.hpp"
#include <iostream>


void SetupGLFW::on_window_change_size(GLFWwindow* window, int width, int height){
    glViewport(0, 0, width, height);
}  

int SetupGLFW::setup(App &app_data){
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    
    app_data.window = glfwCreateWindow(app_data.WIDTH, app_data.HEIGHT, "Learning OpenGL", NULL, NULL);
    if (app_data.window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(app_data.window);
    if (!gladLoadGL(glfwGetProcAddress)){
        std::cout << "Failed to initialize GLAD" << std::endl;
        glfwDestroyWindow(app_data.window);
        glfwTerminate();
        return -1;
    }  

    
    glViewport(0, 0, app_data.WIDTH, app_data.HEIGHT);
    glfwSetFramebufferSizeCallback(app_data.window, SetupGLFW::on_window_change_size);  
    return 0;
}