#ifndef MESH_DRAW_ONCE
#define MESH_DRAW_ONCE

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include "app.hpp"
#include "mesh/mesh.hpp"

namespace MeshDrawer{
    void draw(App& app_data, Mesh mesh);
}

#endif