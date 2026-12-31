#include "2d_draw.hpp"

void GuiDrawer::draw(App& app_data, Mesh mesh){ 
    glUseProgram(mesh.get_shader_program());

    glBindVertexArray(mesh.get_VAO());

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, mesh.get_texture());

    glDrawElements(GL_TRIANGLES, mesh.get_mesh_size(), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void GuiDrawer::draw(App& app_data, const std::vector<Mesh> &meshes){
    for(auto mesh: meshes) draw(app_data, mesh);
}