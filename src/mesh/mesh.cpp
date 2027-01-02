#include "mesh.hpp"
#include <cassert>
#include <iostream> 

raw_mesh::raw_mesh(std::vector<unsigned int> order, unsigned int sh, unsigned int tex){
    shader_program = sh;
    texture = tex;
    //assert(vertices.size() % 3 == 0 && "The number of float passed in Mesh::Mesh must be divisible by 3\n");
    assert(order.size() % 3 == 0 && "The number of triangle passed in Mesh::Mesh must be divisible by 3\n");

    mesh_vertices_cnt = 0;
    for(int i: order) if (i + 1 > mesh_vertices_cnt)
        mesh_vertices_cnt = i + 1;
        
    init_mesh(order);
}

void raw_mesh::init_mesh(std::vector<unsigned int> order){
    mesh_size = order.size();
    GLint currentVAO = 0;
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &currentVAO);
    assert(currentVAO == 0 && "Expected no VAO to be bound!");

    glGenVertexArrays(1, &VAO);  
    glBindVertexArray(VAO);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, order.size() * sizeof(unsigned int), order.data(), GL_STATIC_DRAW);

    // cleaning shit up
    glBindVertexArray(0);
}

void raw_mesh::add_vbo(int info_sz, std::vector<float> vertices){
    assert(vertices.size() % info_sz == 0 && "The number of float passed in Mesh::add_vbo must be divisible by info_sz\n");
    assert(vertices.size() / info_sz >= mesh_vertices_cnt && "The number of vertices passed in Mesh::add_vbo is less than what the EBO asked for\n" );
    
    glBindVertexArray(VAO);

    unsigned int vbo;
    glGenBuffers(1, &vbo);  
    glBindBuffer(GL_ARRAY_BUFFER, vbo);  
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    
    glVertexAttribPointer(VBO.size(), info_sz, GL_FLOAT, GL_FALSE, info_sz * sizeof(float), (void*)0);
    glEnableVertexAttribArray(VBO.size());
    
    VBO.push_back(vbo);

    glBindVertexArray(0);
}

raw_mesh::~raw_mesh(){
    glDeleteVertexArrays(1, &VAO);
    VAO = 0;
    
    glDeleteBuffers(1, &EBO);
    EBO = 0;
    for(auto &vbo: VBO){
        glDeleteBuffers(1, &vbo);
        vbo = 0;
    }
}