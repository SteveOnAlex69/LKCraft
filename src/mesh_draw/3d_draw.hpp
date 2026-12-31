#ifndef MESH_3D_DRAW_ONCE
#define MESH_3D_DRAW_ONCE

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include "global/app.hpp"
#include "mesh/mesh.hpp"
#include "helper/math_matrix.hpp"

#include <string>
#include <vector>
#include <array>

// we are guaranteed that we are using it for the 3d shader.
namespace MeshDrawer{
    
    // assuming input to shader
    void draw(App& app_data, Mesh mesh, 
        std::vector<std::pair<std::string, Matrix4>> arr);

        
    // assuming input to shader
    void draw(App& app_data, const std::vector<Mesh> &meshes, 
        std::vector<std::pair<std::string, Matrix4>> arr);
}

#endif