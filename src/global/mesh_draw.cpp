#include "mesh_draw.hpp"

void MeshDrawer::draw(App& app_data, Mesh mesh){
    glUseProgram(app_data.defaultShader);
    glBindVertexArray(mesh.VAO);
    glDrawElements(GL_TRIANGLES, mesh.mesh_size, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}
