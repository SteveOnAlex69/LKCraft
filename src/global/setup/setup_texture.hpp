#ifndef SETUP_TEXTURE_ONCE
#define SETUP_TEXTURE_ONCE

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "../app.hpp"

namespace SetupTexture{
    unsigned int loadTexture(const char* path);
}

#endif