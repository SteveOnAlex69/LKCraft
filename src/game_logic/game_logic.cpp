#include "game_logic.hpp"
#include "mesh/mesh.hpp"
#include "mesh_draw/3d_draw.hpp"
#include "mesh_draw/2d_draw.hpp"
#include "helper/math_matrix.hpp"
#include "world_building/world.hpp"
#include "gui/gui.hpp"
#include "entity/player.hpp"
#include "block_in_sight.hpp"

#include <iostream>
#include <vector>
#include <array>

Mesh my_mesh;

const float MOVING_SPEED = 0.01;
const float SENSITIVITY = 0.005;
// {x, y, z, yaw, pitch}
Player player;
Gui gui;
World world;

void init_player(App &app_data){
    player = Player(0, 69, 0, 0, 0);
    player.fovX = sqrt((float) app_data.WIDTH / app_data.HEIGHT);

    for(int i = 0; i < 9; ++i) player.set_inventory_slot(i, Item(PLACEABLE, i+1));

    player.set_inventory_slot(8, Item(PLACEABLE, 14));
}

void GameLogic::start_game(App &app_data){
    init_player(app_data);

    glfwSetInputMode(app_data.window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (glfwRawMouseMotionSupported()) {
        glfwSetInputMode(app_data.window, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
    }

    glClearColor(0.6f, 0.8f, 1.0f, 1.0f);
}

void handle_left_click(App& app_data){
    if (player.looking_block.first >= 0){
        Vec3 pos = player.looking_block.second;
        world.set_block(pos.x(), pos.y(), pos.z(), AIR);
    }
}

void handle_right_click(App& app_data){
    Item cur = player.get_inventory_slot(player.get_holding_slot());
    if (cur.item_type == PLACEABLE){
        if (player.looking_block.first >= 0){
            Vec3 pos = player.looking_block.second;
            pos = pos + FaceInfo::get_normal((Face)player.looking_block.first);
            world.set_block(pos.x(), pos.y(), pos.z(), (Block)cur.item_idx);
        }
    }
}

void handle_mouse_click(App& app_data, unsigned int delta){
    static unsigned int delta_left = 250;
    if (glfwGetMouseButton(app_data.window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS){
        if (delta_left >= 250){
            delta_left = 0;
            handle_left_click(app_data);
        }
        delta_left += delta;
    }
    else{
        delta_left = 250;
    }
    
    static unsigned int delta_right = 250;
    if (glfwGetMouseButton(app_data.window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS){
        if (delta_right >= 250){
            delta_right = 0;
            handle_right_click(app_data);
        }
        delta_right += delta;
    }
    else{
        delta_right = 250;
    }
}

void handle_mouse_movement(GLFWwindow* window) {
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
        player.scale_up_fov(std::exp(-0.001 * delta));
    if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS)
        player.scale_up_fov(std::exp(0.001 * delta));

    

    for(int it = 1; it <= 9; ++it){
        if (glfwGetKey(window, GLFW_KEY_0 + it) == GLFW_PRESS){
            player.switch_to_slot(it - 1);
            break;
        }
    }

    handle_mouse_movement(window);
    player.clip();
    handle_mouse_click(app_data, delta);
}

void GameLogic::on_scroll(GLFWwindow* window, double xoffset, double yoffset){
    if (LKMath::equals(yoffset, 0)) return;
    if (yoffset < 0){
        player.front_scroll();
    }
    else if (yoffset > 0){
        player.back_scroll();
    }
}

std::vector<Mesh> meth;
unsigned int total_delta = 0;

void draw_mesh(App &app_data){
    std::vector<std::pair<std::string, Matrix4>> arr;

    Matrix4 mat = player.get_extrinsic_matrix();
    Vec4 ambienceColor = Vec4{{0.6f, 0.8f, 1.0f, -0.003f}};

    if (world.get_block((int)player.x, std::floor(player.y), (int)player.z) == WATER){
        ambienceColor = Vec4{{0.3f, 0.55f, 0.8f, -0.1f}};
    }

    meth = world.get_meshes_radius(app_data, player, 12);
    MeshDrawer::draw(app_data, meth, mat, ambienceColor);
    GuiDrawer::draw(app_data, gui.produce_gui_mesh(app_data, player));
}

void GameLogic::each_frame(App &app_data, unsigned int delta){
    total_delta += delta;
    // clearing the screen
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    player.looking_block = get_looking_at(player, world);

    // now draw
    processInput(app_data, delta);
    draw_mesh(app_data);
}