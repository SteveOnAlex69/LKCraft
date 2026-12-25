#include "game_logic.hpp"
#include "mesh/mesh.hpp"
#include "global/mesh_draw.hpp"
#include "helper/four_matrix.hpp"
#include "player_data.hpp"


#include <iostream>
#include <vector>
#include <array>

Mesh my_mesh;

const float MOVING_SPEED = 0.005;
const float SENSITIVITY = 0.005;
// {x, y, z, yaw, pitch}
PlayerData player;

void GameLogic::start_game(App &app_data){
    player = PlayerData{0, 0, 0, 0, 0};
    std::vector<float> sample_vertices;
    auto GETBIT = [](int x, int j){
        return (x >> j) & 1;
    };
    for(int mask = 0; mask < 8; ++mask) {
        if (GETBIT(mask, 0)) sample_vertices.push_back(0.0f);
        else sample_vertices.push_back(-1.0f);
        if (GETBIT(mask, 1)) sample_vertices.push_back(0.0f);
        else sample_vertices.push_back(-1.0f);
        if (GETBIT(mask, 2)) sample_vertices.push_back(5.0f);
        else sample_vertices.push_back(4.0f);
    }
    std::vector<float> vertices;
    std::vector<float> color;
    std::vector<unsigned int> order;

    for(int i = 0; i < 3; ++i) 
    for(int x = 0; x <= 1; ++x){
        std::vector<unsigned int> v1;
        for(int mask = 0; mask < 8; ++mask) {
            if (GETBIT(mask, i) == x) v1.push_back(mask);
        }

        for(int j = 0; j <= 1; ++j) for(int k = 0; k < 3; ++k){
            int idx = j + k;
            for(int t = 0; t < 3; ++t) {
                vertices.push_back(sample_vertices[v1[idx] * 3 + t]);
            }
            std::pair<float, float> cur_color = app_data.get_UV(0, idx);
            color.push_back(cur_color.first);
            color.push_back(cur_color.second);
            color.push_back(0);
        }
    }

    for(int i = 0; i < (int) vertices.size() / 3; ++i) 
        order.push_back(i);
    
    my_mesh = Mesh(order);
    my_mesh.add_vbo(3, vertices);
    my_mesh.add_vbo(3, color);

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

    player.mouse_movement(dx * SENSITIVITY, dy * SENSITIVITY);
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

    handle_mouse(window);
}

void draw_mesh(App &app_data){
    std::vector<std::pair<std::string, Matrix4>> arr;
    arr.push_back(std::make_pair("transform", player.get_extrinsic_matrix()));
    MeshDrawer::draw(app_data, my_mesh, arr);
}

void GameLogic::each_frame(App &app_data, unsigned int delta){
    // clearing the screen
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // now draw
    processInput(app_data, delta);
    draw_mesh(app_data);
}