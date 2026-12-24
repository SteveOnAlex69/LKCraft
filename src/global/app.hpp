#ifndef APP_ONCE
#define APP_ONCE

#include <glad/gl.h>
#include <GLFW/glfw3.h>

struct App{
    const int WIDTH = 1200;
    const int HEIGHT = 800;
    GLFWwindow* window;
    unsigned int defaultShader;

    App(){
        window = nullptr;
        defaultShader = 0;
    }
};

#endif