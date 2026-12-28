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
    player.fovX = sqrt((float) app_data.WIDTH / app_data.HEIGHT);

    glfwSetInputMode(app_data.window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // Optional: bypass OS mouse acceleration for crisp FPS aiming
    if (glfwRawMouseMotionSupported()) {
        glfwSetInputMode(app_data.window, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
    }

    glClearColor(0.6f, 0.8f, 1.0f, 1.0f);
}

bool check_face(Vec4 p1, Vec4 p2, Vec4 p3){
    // near plane
    if (std::min({p1.z(), p2.z(), p3.z()}) <= 0.1f) return false;
    auto TRIM_DIM = [](Vec4 vec){
        return Vec2{{vec.x() / vec.z(), vec.y() / vec.z()}};
    };

    Vec2 a = TRIM_DIM(p1), b = TRIM_DIM(p2), c = TRIM_DIM(p3);

    auto getArea = [](Vec2 p1, Vec2 p2, Vec2 p3){
        return std::abs(p1.x() * (p2.y() - p3.y()) 
            + p2.x() * (p3.y() - p1.y())
            + p3.x() * (p1.y() - p2.y()));
    };

    Vec2 center{{0, 0}};
    float v1 = getArea(center, a, b) + getArea(center, b, c) + getArea(center, c, a);
    float v2 = getArea(a, b, c);
    return LKMath::equals(v1, v2);
}

std::pair<int, Vec3> get_looking_at(App& app_data){
    Vec3 player_pos{{player.x, player.y, player.z}};
    float best_ans = 5;
    std::pair<int, Vec3> ans = {-1, Vec3{{0, 0, 0}}};
    auto GETBIT = [](int mask, int i){return (mask >> i) & 1;};

    float bro = 0;
    std::vector<int> block_pos;

    int px = (int)round(player.x), py = (int)round(player.y), pz = (int)round(player.z);

    const int r = 5;
    for(int x = -r+px; x <= r+px; ++x)
    for(int y = -r+py; y <= r+py; ++y)
    for(int z = -r+pz; z <= r+pz; ++z){
        Block cur = world.get_block(x, y, z);
        if (cur == AIR) continue;
        Vec4 vertices[8];
        for(int mask = 0; mask < 8; ++mask){
            vertices[mask].x() = 1.0f * (x + GETBIT(mask, 0));
            vertices[mask].y() = 1.0f * (y + GETBIT(mask, 1));
            vertices[mask].z() = 1.0f * (z + GETBIT(mask, 2));
            vertices[mask].w() = 1;
        }        

        Matrix4 retard = player.get_extrinsic_matrix();
        for(int mask = 0; mask < 8; ++mask)
            vertices[mask] = retard * vertices[mask];        

        for(int f = 0; f < 6; ++f){
            Vec3 normal = FaceInfo::get_normal((Face)f);
            Vec3 face_pos = Vec3{{x + 0.5f, y + 0.5f, z + 0.5f}} + normal * 0.5f;
            if (normal.dot(face_pos - player_pos) > 0) continue;
            
            std::vector<Vec4> idx;
            for(int mask = 0; mask < 8; ++mask) if (GETBIT(mask, f / 2) == f % 2){
                idx.push_back(vertices[mask]);
            }

            if ((face_pos - player_pos).dist() < best_ans) {
                if (check_face(idx[0], idx[1], idx[3]) 
                    || check_face(idx[0], idx[2], idx[3])) {
                    best_ans = (face_pos - player_pos).dist(); 
                    ans = std::make_pair(f, Vec3{{x * 1.0f, y * 1.0f, z * 1.0f}});
                }
            }
        }
    }

    return ans;
}

void handle_mouse_click(App& app_data, unsigned int delta){
    static unsigned int delta_tot = 250;
    if (glfwGetMouseButton(app_data.window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS){
        if (delta_tot >= 250){
            delta_tot = 0;
            std::pair<int, Vec3> looking = get_looking_at(app_data);
            if (looking.first >= 0){
                Vec3 pos = looking.second;
                world.set_block(pos.x(), pos.y(), pos.z(), AIR);
            }
        }
        delta_tot += delta;
    }
    else{
        delta_tot = 250;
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

    handle_mouse_movement(window);
    player.clip();
    handle_mouse_click(app_data, delta);
}

std::vector<Mesh> meth;
unsigned int total_delta = 0;

void draw_mesh(App &app_data){
    std::vector<std::pair<std::string, Matrix4>> arr;

    Matrix4 mat = player.get_extrinsic_matrix();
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