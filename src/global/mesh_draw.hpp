#ifndef MESH_DRAW_ONCE
#define MESH_DRAW_ONCE

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include "app.hpp"
#include "mesh/mesh.hpp"

#include <string>
#include <vector>
#include <array>

namespace MeshDrawer{
    
    // assuming no input to shader
    void draw(App& app_data, Mesh mesh);
    
    // assuming input to shader
    void draw(App& app_data, Mesh mesh, std::vector<
        std::pair<std::string, std::array<float, 16>>> arr);
}

#endif