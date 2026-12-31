#include "3d_draw.hpp"

void MeshDrawer::draw(App& app_data, Mesh mesh, 
    std::vector<std::pair<std::string, Matrix4>> arr){ 
    glUseProgram(app_data.shader3D);
    for(std::pair<std::string, Matrix4> i: arr){
        unsigned int loc = glGetUniformLocation(app_data.shader3D, i.first.c_str());;
        glUniformMatrix4fv(loc, 1, GL_TRUE, i.second.data());
    }

    glBindVertexArray(mesh.get_VAO());

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, mesh.get_texture());

    glDrawElements(GL_TRIANGLES, mesh.get_mesh_size(), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void MeshDrawer::draw(App& app_data, const std::vector<Mesh> &meshes, 
    std::vector<std::pair<std::string, Matrix4>> arr){
    glUseProgram(app_data.shader3D);

    for(std::pair<std::string, Matrix4> i: arr){
        unsigned int loc = glGetUniformLocation(app_data.shader3D, i.first.c_str());;
        glUniformMatrix4fv(loc, 1, GL_TRUE, i.second.data());
    }

    for(const auto &mesh: meshes){
        glBindTexture(GL_TEXTURE_2D, mesh.get_texture());
        glActiveTexture(GL_TEXTURE0);

        glBindVertexArray(mesh.get_VAO());
        glDrawElements(GL_TRIANGLES, mesh.get_mesh_size(), GL_UNSIGNED_INT, 0);
    }
    glBindVertexArray(0);
}