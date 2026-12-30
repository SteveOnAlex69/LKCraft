#include "2d_draw.hpp"

void GuiDrawer::draw(App& app_data, Mesh mesh){ 
    glUseProgram(app_data.shader2D);

    glBindVertexArray(mesh.VAO());

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, app_data.gui_atlas);

    glDrawElements(GL_TRIANGLES, mesh.mesh_size(), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void GuiDrawer::draw(App& app_data, const std::vector<Mesh> &meshes){
    glUseProgram(app_data.shader2D);

    glBindTexture(GL_TEXTURE_2D, app_data.gui_atlas);
    glActiveTexture(GL_TEXTURE0);

    for(const auto &mesh: meshes){
        glBindVertexArray(mesh.VAO());
        glDrawElements(GL_TRIANGLES, mesh.mesh_size(), GL_UNSIGNED_INT, 0);

    }
    glBindVertexArray(0);
}