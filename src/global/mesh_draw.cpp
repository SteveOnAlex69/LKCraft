#include "mesh_draw.hpp"

void MeshDrawer::draw(App& app_data, Mesh mesh){
    glUseProgram(app_data.defaultShader);

    glBindVertexArray(mesh.VAO);
    glDrawElements(GL_TRIANGLES, mesh.mesh_size, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void MeshDrawer::draw(App& app_data, Mesh mesh, std::vector<
    std::pair<std::string, std::array<float, 16>>> arr){ 
    
    glUseProgram(app_data.defaultShader);

    for(std::pair<std::string, std::array<float, 16>> i: arr){
        int loc = glGetUniformLocation(app_data.defaultShader, i.first.c_str());
        glUniformMatrix4fv(loc, 1, GL_TRUE, i.second.data());
    }

    glBindVertexArray(mesh.VAO);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, app_data.atlas);

    glDrawElements(GL_TRIANGLES, mesh.mesh_size, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}