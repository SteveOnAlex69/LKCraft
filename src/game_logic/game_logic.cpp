#include "game_logic.hpp"
#include "mesh/mesh.hpp"
#include "global/mesh_draw.hpp"


#include <iostream>
#include <vector>
#include <array>

Mesh my_mesh;

const float MOVING_SPEED = 0.005;
const float SENSITIVITY = 0.005;
// {x, y, z, yaw, pitch}
std::array<float, 5> player_pos;

void GameLogic::start_game(App &app_data){
    player_pos = {{0, 0, 0, 0, 0}};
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
    my_mesh.add_vbo(vertices);
    my_mesh.add_vbo(color);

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
    float dx = xpos - lastMousePos[0];
    float dy = lastMousePos[1] - ypos; 
    lastMousePos = {{xpos, ypos}};

    player_pos[3] += dx * SENSITIVITY;
    player_pos[4] += dy * SENSITIVITY;

    // Clamp pitch
    const float PI = std::acos(-1);
    player_pos[4] = std::max(-PI / 2, std::min(PI / 2, player_pos[4]));
}

void processInput(App &app_data, unsigned int delta){
    auto window = app_data.window;
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    float distance_moved = delta * MOVING_SPEED;
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS){
        player_pos[1] += distance_moved;
    }
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS){
        player_pos[1] -= distance_moved;
    }

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){
        player_pos[0] += std::sin(player_pos[3]) * distance_moved;
        player_pos[2] += std::cos(player_pos[3]) * distance_moved;
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){
        player_pos[0] -= std::sin(player_pos[3]) * distance_moved;
        player_pos[2] -= std::cos(player_pos[3]) * distance_moved;
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS){
        player_pos[0] -= std::cos(player_pos[3]) * distance_moved;
        player_pos[2] += std::sin(player_pos[3]) * distance_moved;
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS){
        player_pos[0] += std::cos(player_pos[3]) * distance_moved;
        player_pos[2] -= std::sin(player_pos[3]) * distance_moved;
    }

    handle_mouse(window);
}

std::array<float, 16> multiply(const std::array<float, 16>& a, const std::array<float, 16>& b) {
    std::array<float, 16> res{};
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            float sum = 0.0f;
            for (int k = 0; k < 4; ++k) {
                sum += a[r * 4 + k] * b[k * 4 + c];
            }
            res[r * 4 + c] = sum;
        }
    }
    return res;
}

std::array<float, 16> obtain_matrix(){

    std::array<float, 16> translation = {{
        1, 0, 0, -player_pos[0],
        0, 1, 0, -player_pos[1],
        0, 0, 1, -player_pos[2],
        0, 0, 0, 1
    }};

    float c = std::cos(player_pos[3]), s = std::sin(player_pos[3]);
    std::array<float, 16> rotate_yaw = {{
        c, 0, -s, 0,
        0, 1, 0, 0,
        s, 0, c, 0,
        0, 0, 0, 1
    }};

    c = std::cos(player_pos[4]), s = std::sin(player_pos[4]);
    std::array<float, 16> rotate_pitch = {{
        1, 0, 0, 0,
        0, c, -s, 0,
        0, s, c, 0,
        0, 0, 0, 1
    }};

    std::array<float, 16> ans = multiply(multiply(rotate_pitch, rotate_yaw), translation);
    return ans;
}

void draw_mesh(App &app_data){
    std::vector<std::pair<std::string, std::array<float, 16>>> arr;
    arr.push_back(std::make_pair("transform", obtain_matrix()));
    MeshDrawer::draw(app_data, my_mesh, arr);
}

void GameLogic::each_frame(App &app_data, unsigned int delta){
    // clearing the screen
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // now draw
    processInput(app_data, delta);
    draw_mesh(app_data);
}