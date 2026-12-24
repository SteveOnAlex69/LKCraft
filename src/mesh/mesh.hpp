#ifndef MESH_ONCE
#define MESH_ONCE

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <vector>

struct Mesh{
    unsigned int VBO, VAO, EBO;
    unsigned int mesh_size;
    
    Mesh();
    Mesh(std::vector<float> vertices, std::vector<unsigned int> order);

private:
    void init_mesh(std::vector<float> vertices, std::vector<unsigned int> order);
};


#endif