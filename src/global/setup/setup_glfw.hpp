#ifndef SETUP_GLFW_ONCE
#define SETUP_GLFW_ONCE

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "../app.hpp"

namespace SetupGLFW{
    int setup(App &app_data);
    void on_window_change_size(GLFWwindow* window, int width, int height);
}

#endif