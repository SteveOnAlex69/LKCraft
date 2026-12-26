#ifndef FACE_ONCE
#define FACE_ONCE

#include "helper/three_vector.hpp"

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
            1.0f * FaceInfo::face_normal[val + 2]}};
    }

    std::array<int, 3> get_normal_raw(Face f){
        int val = (int)f * 3;
        return {{ FaceInfo::face_normal[val], FaceInfo::face_normal[val + 1],  FaceInfo::face_normal[val + 2]}};
    }
}

#endif