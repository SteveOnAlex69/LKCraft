#ifndef MESH_ONCE
#define MESH_ONCE

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <vector>

struct Mesh{
    unsigned int VAO, EBO;
    std::vector<unsigned int> VBO;
    unsigned int mesh_size;
    unsigned int mesh_vertices_cnt;
    
    Mesh();
    Mesh(std::vector<unsigned int> order);
    void add_vbo(int info_sz, std::vector<float> vbo);

private:
    void init_mesh(std::vector<unsigned int> order);
};


#endif