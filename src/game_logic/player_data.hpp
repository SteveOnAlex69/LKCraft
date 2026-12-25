#ifndef PLAYER_DATA_ONCE
#define PLAYER_DATA_ONCE

#include "helper/four_matrix.hpp"
#include <cmath>

struct PlayerData{
    float x, y, z;
    float yaw, pitch;

    PlayerData(){
        x = y = z = yaw = pitch = 0;
    }
    PlayerData(float _x, float _y, float _z, float _yaw, float _pitch){
        x = _x;
        y = _y;  
        z = _z;
        yaw = _yaw;  
        pitch = _pitch;
    }
    
    // clipping player position
    void clip(){ 
        const float CAP = 30000000;
        x = std::max(std::min(x, CAP), -CAP);
        y = std::max(std::min(y, CAP), -CAP);
        z = std::max(std::min(z, CAP), -CAP);

        const float PI = std::acos(-1);
        pitch = std::max(std::min(pitch, PI / 2), -PI / 2);
        if (yaw > 2 * PI) yaw -= 2 * PI;
        if (yaw < 0) yaw += 2 * PI;
    }

    void walk_forward(float d){
        x += std::sin(yaw) * d;
        z += std::cos(yaw) * d;
    }
    void walk_left(float d){
        x -= std::cos(yaw) * d;
        z += std::sin(yaw) * d;
    }
    void walk_backward(float d){walk_forward(-d);}
    void walk_right(float d){walk_left(-d);}
    void up(float d){y += d;}
    void down(float d){y -= d;}

    void mouse_movement(float dx, float dy){
        yaw += dx;
        pitch += dy;
    }

    // how should the outside world transform wrt the player
    Matrix4 get_extrinsic_matrix(){
        Matrix4 translation{{
            1, 0, 0, -x,
            0, 1, 0, -y,
            0, 0, 1, -z,
            0, 0, 0, 1
        }};

        float c = std::cos(yaw), s = std::sin(yaw);
        Matrix4 rotate_yaw{{
            c, 0, -s, 0,
            0, 1, 0, 0,
            s, 0, c, 0,
            0, 0, 0, 1
        }};

        c = std::cos(pitch), s = std::sin(pitch);
        Matrix4 rotate_pitch{{
            1, 0, 0, 0,
            0, c, -s, 0,
            0, s, c, 0,
            0, 0, 0, 1
        }};

        Matrix4 ans = rotate_pitch * rotate_yaw * translation;
        return ans;
    }
};

#endif