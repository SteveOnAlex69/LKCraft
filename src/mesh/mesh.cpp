#include "mesh.hpp"
#include <cassert>
#include <iostream> 

Mesh::Mesh(){
    VBO = VAO = EBO = 0;
    mesh_size = 0;
}

Mesh::Mesh(std::vector<float> vertices, std::vector<unsigned int> order){
    assert(vertices.size() % 3 == 0 && "The number of float passed in Mesh::Mesh must be divisible by 3\n");
    assert(order.size() % 3 == 0 && "The number of triangle passed in Mesh::Mesh must be divisible by 3\n");

    for(int i: order) {
        assert(i < (int) vertices.size() / 3
            && "The number in order fall out of range in Mesh::Mesh\n");
    }

    init_mesh(vertices, order);
}

void Mesh::init_mesh(std::vector<float> vertices, std::vector<unsigned int> order){
    mesh_size = order.size();
    GLint currentVAO = 0;
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &currentVAO);
    assert(currentVAO == 0 && "Expected no VAO to be bound!");

    glGenVertexArrays(1, &VAO);  
    glBindVertexArray(VAO);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, order.size() * sizeof(unsigned int), order.data(), GL_STATIC_DRAW);
    
    glGenBuffers(1, &VBO);  
    glBindBuffer(GL_ARRAY_BUFFER, VBO);  
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);  

    // cleaning shit up
    glBindVertexArray(0);
}