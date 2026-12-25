#ifndef SETUP_SHADER_ONCE
#define SETUP_SHADER_ONCE

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "../app.hpp"

namespace SetupShader{
    unsigned int setup(App &app_data);
}

#endif