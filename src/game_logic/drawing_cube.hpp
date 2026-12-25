#ifndef DRAWING_CUBE_ONCE
#define DRAWING_CUBE_ONCE

#include <vector>
#include "global/app.hpp"
#include "helper/three_vector.hpp"
#include "helper/math_functions.hpp"

enum Face{
    NORTH = 0,
    SOUTH = 1,
    BOT = 2,
    TOP = 3,
    WEST = 4,
    EAST = 5
};

namespace DrawingCube{

    float get_face_lighting(int x, int y, int z, Face face){
        // simplified, should be fixed later
        // but at that point, probably add gpu shading calculation
        const Vec3 sun{{100, 300, 100}};
        const Vec3 pos = {{x + 0.5f, y + 0.5f, z + 0.5f}};
        const Vec3 diff = (sun - pos).normalize();
        Vec3 norm;

        float value = 0;
        switch(face){
            case NORTH:
                norm = Vec3{{-1.0f, 0.0f, 0.0f}};
                break;
            case SOUTH:
                norm = Vec3{{1.0f, 0.0f, 0.0f}};
                break;
            case BOT:
                norm = Vec3{{0.0f, -1.0f, 0.0f}};
                break;
            case TOP:
                norm = Vec3{{0.0f, 1.0f, 0.0f}};
                break;
            case WEST:
                norm = Vec3{{0.0f, 0.0f, -1.0f}};
                break;
            case EAST:
                norm = Vec3{{0.0f, 0.0f, 1.0f}};
                break;
        }
        value = norm.dot(diff);
        //value = LKMath::sigmoid(value * 5);
        value = LKMath::remap(value, -1, 1, 0.5, 1.0);
        // swish them between 0 and 1
        return value;
    }

    std::vector<float> draw_face(App& app_data, int x, int y, int z, Face face){
        
        auto GETBIT = [](int x, int j){
            return (x >> j) & 1;
        };
        std::vector<float> vertices;

        int i = (int) face / 2, bit = (int) face % 2;
        std::vector<unsigned int> v1;
        for(int mask = 0; mask < 8; ++mask) {
            if (GETBIT(mask, i) == bit) v1.push_back(mask);
        }

        float face_lighting = get_face_lighting(x, y, z, face);

        for(int j = 0; j <= 1; ++j) for(int k = 0; k < 3; ++k){
            int idx = j + k;
            vertices.push_back(x + GETBIT(v1[idx], 0));
            vertices.push_back(y + GETBIT(v1[idx], 1));
            vertices.push_back(z + GETBIT(v1[idx], 2));
            std::pair<float, float> cur_color = app_data.get_UV(0, idx);
            vertices.push_back(cur_color.first);
            vertices.push_back(cur_color.second);
            vertices.push_back(face_lighting);
        }

        return vertices;
    } 
}

#endif