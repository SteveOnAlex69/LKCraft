#ifndef MESH_ONCE
#define MESH_ONCE

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <memory>

struct raw_mesh{
    unsigned int shader_program, texture;
    unsigned int VAO = 0, EBO = 0;
    std::vector<unsigned int> VBO;
    unsigned int mesh_size = 0;
    unsigned int mesh_vertices_cnt = 0;
    
    raw_mesh() = default;
    raw_mesh(std::vector<unsigned int> order, unsigned int sh, unsigned int tex = 0);
    void add_vbo(int info_sz, std::vector<float> vbo);

    ~raw_mesh();


    raw_mesh(const raw_mesh&) = delete;
    raw_mesh& operator=(const raw_mesh&) = delete;

    raw_mesh(raw_mesh&&) = delete;
    raw_mesh& operator=(raw_mesh&&) = delete;
private:
    void init_mesh(std::vector<unsigned int> order);
};

struct Mesh{
    std::shared_ptr<raw_mesh> son_mex;
    Mesh(){
        son_mex = nullptr;
    }

    Mesh(std::vector<unsigned int> order, unsigned int shader_program, unsigned int texture = 0){
        son_mex = std::make_shared<raw_mesh>(order, shader_program, texture);
    }

    void add_vbo(int info_sz, std::vector<float> vbo){
        son_mex -> add_vbo(info_sz, vbo);
    }

    unsigned int get_VAO() const {return son_mex -> VAO;}
    unsigned int get_mesh_size() const {return son_mex -> mesh_size;}
    unsigned int get_shader_program() const {return son_mex -> shader_program;}
    unsigned int get_texture() const {return son_mex -> texture;}
};


#endif