#include "game_logic.hpp"
#include "mesh/mesh.hpp"
#include "global/mesh_draw.hpp"
#include "helper/four_matrix.hpp"
#include "player_data.hpp"
#include "drawing_cube.hpp"
#include "world_building/chunk.hpp"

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

    std::vector<float> vertices, color;
    std::vector<unsigned int> order;
    
    Chunk cunk;
    for(int x = 0; x < 16; ++x)
    for(int z = 0; z < 16; ++z) 
    for(int y = 1; y <= 3; ++y) 
        cunk.set_block(x, y, z, (Block) y);

    unsigned int cnt = 0;
    std::vector<std::array<unsigned int, 5>> chunk_mesh = cunk.get_drawable_faces();
    for(auto i: chunk_mesh){
        int x = i[0] + 16, y = i[1], z = i[2] + 16, bl = i[3];
        for(int f = 0; f < 6; ++f){
            if (i[4] % 2){
                std::vector<float> cur = DrawingCube::draw_face(app_data, x, y, z, (Block)bl, (Face)f);
                for(int i = 0; i < cur.size(); i += 24){
                    for(int t = 0; t < 24; t += 6){
                        for(int j = 0; j < 3; ++j) 
                            vertices.push_back(cur[i + t + j]);
                        for(int j = 3; j < 6; ++j) 
                            color.push_back(cur[i + t + j]);
                    }
                    order.push_back(cnt + 0);
                    order.push_back(cnt + 1);
                    order.push_back(cnt + 2);
                    
                    order.push_back(cnt + 3);
                    order.push_back(cnt + 2);
                    order.push_back(cnt + 1);
                    cnt += 4;
                }
            }
            i[4] /= 2;
        }   
    }

    std::cout << "Number of floats: " << vertices.size() << "\n";
    std::cout << "Number of triangles: " << order.size() / 2 << "\n";
    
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