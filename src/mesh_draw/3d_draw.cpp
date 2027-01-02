#include "3d_draw.hpp"

void MeshDrawer::draw(App& app_data, Mesh mesh, 
    Matrix4 transform, Vec4 vAmbience){ 
    glUseProgram(app_data.shader3D);

    unsigned int loc1 = glGetUniformLocation(app_data.shader3D, "transform");
    glUniformMatrix4fv(loc1, 1, GL_TRUE, transform.data());
    unsigned int loc2 = glGetUniformLocation(app_data.shader3D, "vAmbience");
    glUniform4fv(loc2, 1, vAmbience.data());

    glBindVertexArray(mesh.get_VAO());

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, mesh.get_texture());

    glDrawElements(GL_TRIANGLES, mesh.get_mesh_size(), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void MeshDrawer::draw(App& app_data, const std::vector<Mesh> &meshes, 
    Matrix4 transform, Vec4 vAmbience){
    for(auto mesh: meshes) 
        draw(app_data, mesh, transform, vAmbience);
        /*
    glUseProgram(app_data.shader3D);

    unsigned int loc1 = glGetUniformLocation(app_data.shader3D, "transform");
    glUniformMatrix4fv(loc1, 1, GL_TRUE, transform.data());
    unsigned int loc2 = glGetUniformLocation(app_data.shader3D, "vAmbience");
    glUniform4fv(loc2, 1, vAmbience.data());

    for(const auto &mesh: meshes){
        glBindTexture(GL_TEXTURE_2D, mesh.get_texture());
        glActiveTexture(GL_TEXTURE0);

        glBindVertexArray(mesh.get_VAO());
        glDrawElements(GL_TRIANGLES, mesh.get_mesh_size(), GL_UNSIGNED_INT, 0);
    }
    glBindVertexArray(0);*/
}