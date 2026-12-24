#include "game_logic.hpp"
#include "mesh/mesh.hpp"
#include "global/mesh_draw.hpp"

Mesh my_mesh;
void GameLogic::start_game(App &app_data){
    std::vector<float> vertices = {
        -0.5f, -0.5f, 0.33f,
        0.5f, -0.5f, 0.66f,
        -0.5f, 0.5f, 0.66f,
        0.5f,  0.5f, 1.0f,
    };  
    std::vector<unsigned int> order = {
        0, 1, 3,
        0, 2, 3
    };
    my_mesh = Mesh(vertices, order);
}


void processInput(App &app_data){
    auto window = app_data.window;
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS){
        glClearColor(0.2f, 0.6f, 0.6f, 1.0f);
    }
    else if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_RELEASE){
        glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
    }
}

void GameLogic::each_frame(App &app_data, unsigned int delta){
    // clearing the screen
    glClear(GL_COLOR_BUFFER_BIT);

    // now draw
    processInput(app_data);
    MeshDrawer::draw(app_data, my_mesh);
}