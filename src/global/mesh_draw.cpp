#include "mesh_draw.hpp"

void MeshDrawer::draw(App& app_data, Mesh mesh){
    glUseProgram(app_data.defaultShader);

    glBindVertexArray(mesh.VAO());
    glDrawElements(GL_TRIANGLES, mesh.mesh_size(), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void MeshDrawer::draw(App& app_data, Mesh mesh, 
    std::vector<std::pair<std::string, Matrix4>> arr){ 
    
    glUseProgram(app_data.defaultShader);

    for(std::pair<std::string, Matrix4> i: arr){
        unsigned int loc = glGetUniformLocation(app_data.defaultShader, i.first.c_str());;
        glUniformMatrix4fv(loc, 1, GL_TRUE, i.second.data());
    }

    glBindVertexArray(mesh.VAO());

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, app_data.atlas);

    glDrawElements(GL_TRIANGLES, mesh.mesh_size(), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void MeshDrawer::draw(App& app_data, const std::vector<Mesh> &meshes, 
    std::vector<std::pair<std::string, Matrix4>> arr){
    glUseProgram(app_data.defaultShader);

    for(std::pair<std::string, Matrix4> i: arr){
        unsigned int loc = glGetUniformLocation(app_data.defaultShader, i.first.c_str());;
        glUniformMatrix4fv(loc, 1, GL_TRUE, i.second.data());
    }
    glBindTexture(GL_TEXTURE_2D, app_data.atlas);
    glActiveTexture(GL_TEXTURE0);

    for(const auto &mesh: meshes){
        glBindVertexArray(mesh.VAO());
        glDrawElements(GL_TRIANGLES, mesh.mesh_size(), GL_UNSIGNED_INT, 0);

    }
    glBindVertexArray(0);
}