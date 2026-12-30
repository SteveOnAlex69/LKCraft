#ifndef GUI_2D_DRAW_ONCE
#define GUI_2D_DRAW_ONCE

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include "global/app.hpp"
#include "mesh/mesh.hpp"
#include "helper/math_matrix.hpp"

#include <string>
#include <vector>
#include <array>

namespace GuiDrawer{
    void draw(App& app_data, Mesh mesh);
    void draw(App& app_data, const std::vector<Mesh> &meshes);
}

#endif