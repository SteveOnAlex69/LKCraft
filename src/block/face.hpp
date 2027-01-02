#ifndef FACE_ONCE
#define FACE_ONCE

#include "helper/math_vector.hpp"

enum Face: uint8_t{
    NORTH = 0,
    SOUTH = 1,
    BOT = 2,
    TOP = 3,
    WEST = 4,
    EAST = 5
};

namespace FaceInfo{
    int8_t face_normal[] = {
        -1, 0, 0,
        1, 0, 0,
        0, -1, 0,
        0, 1, 0,
        0, 0, -1,
        0, 0, 1
    };
    Vec3 get_normal(Face f){
        int val = (int)f * 3;
        return Vec3{{1.0f * FaceInfo::face_normal[val],
            1.0f * FaceInfo::face_normal[val + 1],
            1.0f * FaceInfo::face_normal[val + 2]
        }};
    }

    std::array<int, 3> get_normal_raw(Face f){
        int val = (int)f * 3;
        return {{ FaceInfo::face_normal[val], FaceInfo::face_normal[val + 1],  FaceInfo::face_normal[val + 2]}};
    }

    // used for asset rendering
    Vec3 sun = Vec3{{-100, 300, 100}}.normalize();
    float face_color[] = {
        LKMath::remap(get_normal(NORTH).dot(sun), -1, 1, 0.3, 1.0),
        LKMath::remap(get_normal(SOUTH).dot(sun), -1, 1, 0.3, 1.0),
        LKMath::remap(get_normal(BOT).dot(sun), -1, 1, 0.3, 1.0),
        LKMath::remap(get_normal(TOP).dot(sun), -1, 1, 0.3, 1.0),
        LKMath::remap(get_normal(WEST).dot(sun), -1, 1, 0.3, 1.0),
        LKMath::remap(get_normal(EAST).dot(sun), -1, 1, 0.3, 1.0),
    };

}

#endif