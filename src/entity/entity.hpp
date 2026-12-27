#ifndef ENTITY_ONCE
#define ENTITY_ONCE

#include "helper/math_matrix.hpp"
#include <cmath>

struct Entity{
    float x, y, z;
    float yaw, pitch;

    Entity(){
        x = y = z = yaw = pitch = 0;
    }
    Entity(float _x, float _y, float _z, float _yaw, float _pitch){
        x = _x;
        y = _y;  
        z = _z;
        yaw = _yaw;  
        pitch = _pitch;
    }
    
    // clipping position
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

    void rotate_head(float dx, float dy){
        yaw += dx;
        pitch += dy;
    }
};

#endif