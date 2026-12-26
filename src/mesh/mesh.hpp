#ifndef MESH_ONCE
#define MESH_ONCE

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <memory>

struct raw_mesh{
    unsigned int VAO = 0, EBO = 0;
    std::vector<unsigned int> VBO;
    unsigned int mesh_size = 0;
    unsigned int mesh_vertices_cnt = 0;
    
    raw_mesh() = default;
    raw_mesh(std::vector<unsigned int> order);
    void add_vbo(int info_sz, std::vector<float> vbo);
private:
    void init_mesh(std::vector<unsigned int> order);
};

struct Mesh{
    std::shared_ptr<raw_mesh> son_mex;
    Mesh(){
        son_mex = nullptr;
    }

    Mesh(std::vector<unsigned int> order){
        son_mex = std::make_shared<raw_mesh>(order);
    }

    void add_vbo(int info_sz, std::vector<float> vbo){
        son_mex -> add_vbo(info_sz, vbo);
    }

    unsigned int VAO() const {return son_mex -> VAO;}
    unsigned int mesh_size() const {return son_mex -> mesh_size;}

};


#endif