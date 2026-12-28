#ifndef BLOCKINSIGHT_ONCE
#define BLOCKINSIGHT_ONCE

#include <vector>
#include "global/face.hpp"
#include "entity/player.hpp"
#include "world_building/world.hpp"
#include "helper/math_functions.hpp"
#include "helper/math_vector.hpp"
#include "helper/math_matrix.hpp"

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

std::pair<int, Vec3> get_looking_at(const Player &player, World &world){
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

#endif