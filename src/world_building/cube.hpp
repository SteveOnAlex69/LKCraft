#ifndef CUBE_ONCE
#define CUBE_ONCE

#include <cassert>
#include <vector>
#include <iostream>
#include "global/app.hpp"
#include "helper/math_matrix.hpp"
#include "helper/math_functions.hpp"
#include "block/block_info.hpp"

namespace DrawingCube{
    float get_face_lighting(int x, int y, int z, Face face){
        // simplified, should be fixed later
        // but at that point, probably add gpu shading calculation
        const Vec3 sun{{-100, 300, 100}};
        const Vec3 pos = {{x + 0.5f, y + 0.5f, z + 0.5f}};
        const Vec3 diff = (sun - pos).normalize();

        float value = 0;
        int val = (int)face * 3;
        
        Vec3 norm = FaceInfo::get_normal(face);
        value = norm.dot(diff);
        value = LKMath::remap(value, -1, 1, 0.3, 1.0);
        return value;
    }

    std::array<unsigned int, 4> get_vertices_draw_order(Face face){
        switch (face){
            case NORTH:
                return {{0, 4, 2, 6}};
            case SOUTH:
                return {{1, 5, 3, 7}};
            case BOT:
                return {{0, 1, 4, 5}};
            case TOP:
                return {{2, 3, 6, 7}};
            case WEST:
                return {{0, 1, 2, 3}};
            case EAST:
                return {{4, 5, 6, 7}};
        }
        assert(false && "What the hell are you doing?");
    }

    std::vector<float> draw_face(App& app_data, int x, int y, int z, Block block, Face face){
        auto GETBIT = [](int x, int j){
            return (x >> j) & 1;
        };
        std::vector<float> vertices;
        int i = (int) face / 2, bit = (int) face % 2;
        std::array<unsigned int, 4> v1 = get_vertices_draw_order(face);
        float face_lighting = get_face_lighting(x, y, z, face);
        int texId = BlockInfo::get_texture_id(block, face);

        Vec3 dim = BlockInfo::get_block_dim(block);

        for(int idx = 0; idx <= 3; ++idx) {
            vertices.push_back(x + GETBIT(v1[idx], 0) * dim.x());
            vertices.push_back(y + GETBIT(v1[idx], 1) * dim.y());
            vertices.push_back(z + GETBIT(v1[idx], 2) * dim.z());
            std::pair<float, float> cur_color = app_data.get_UV(texId, idx);
            vertices.push_back(cur_color.first);
            vertices.push_back(cur_color.second);
            vertices.push_back(face_lighting);
        }

        return vertices;
    } 
}

#endif