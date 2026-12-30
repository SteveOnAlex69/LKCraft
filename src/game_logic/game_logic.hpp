#ifndef GAME_LOGIC_ONCE
#define GAME_LOGIC_ONCE

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "global/app.hpp"

namespace GameLogic{
    void start_game(App &app_data);
    void each_frame(App &app_data, unsigned int delta);
    void on_scroll(GLFWwindow* window, double xoffset, double yoffset);
}


#endif