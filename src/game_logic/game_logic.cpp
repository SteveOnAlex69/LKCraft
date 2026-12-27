#include "game_logic.hpp"
#include "mesh/mesh.hpp"
#include "global/mesh_draw.hpp"
#include "helper/math_matrix.hpp"
#include "world_building/world.hpp"
#include "entity/player.hpp"

#include <iostream>
#include <vector>
#include <array>

Mesh my_mesh;

const float MOVING_SPEED = 0.01;
const float SENSITIVITY = 0.005;
// {x, y, z, yaw, pitch}
Player player;
World world;

void GameLogic::start_game(App &app_data){
    player = Player(0, 69, 0, 0, 0);

    glfwSetInputMode(app_data.window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // Optional: bypass OS mouse acceleration for crisp FPS aiming
    if (glfwRawMouseMotionSupported()) {
        glfwSetInputMode(app_data.window, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
    }

    glClearColor(0.6f, 0.8f, 1.0f, 1.0f);
}



void handle_mouse(GLFWwindow* window) {
    static std::array<double, 2> lastMousePos;
    static bool firstMouse = true;

    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);
    if (firstMouse) {
        lastMousePos = {{xpos, ypos}};
        firstMouse = false;
    }
    float dx = float(xpos - lastMousePos[0]);
    float dy = float(lastMousePos[1] - ypos); 
    lastMousePos = {{xpos, ypos}};

    player.rotate_head(dx * SENSITIVITY, dy * SENSITIVITY);
}

void processInput(App &app_data, unsigned int delta){
    auto window = app_data.window;
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    float distance_moved = delta * MOVING_SPEED;
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        player.up(distance_moved);
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        player.down(distance_moved);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        player.walk_forward(distance_moved);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        player.walk_backward(distance_moved);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        player.walk_left(distance_moved);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        player.walk_right(distance_moved);

        
    if (glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS)
        player.fov /= std::exp(0.001 * delta);
    if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS)
        player.fov *= std::exp(0.001 * delta);

    handle_mouse(window);
    player.clip();
}

std::vector<Mesh> meth;
unsigned int total_delta = 0;

void draw_mesh(App &app_data){
    std::vector<std::pair<std::string, Matrix4>> arr;

    Matrix4 bruh{{
        1, 0, 0, 0,
        0, 1, 0, 0,
        0, 0, player.fov, 0,
        0, 0, 0, 1,
    }};
    Matrix4 mat = bruh * player.get_extrinsic_matrix();
    arr.push_back(std::make_pair("transform", mat));

    meth = world.get_meshes_radius(app_data, player, 12);
    MeshDrawer::draw(app_data, meth, arr);
}

void GameLogic::each_frame(App &app_data, unsigned int delta){
    total_delta += delta;
    // clearing the screen
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // now draw
    processInput(app_data, delta);
    draw_mesh(app_data);
}