#ifndef FRUSTUM_CULLING_ONCE
#define FRUSTUM_CULLING_ONCE

#include "entity/player.hpp"
#include "helper/math_functions.hpp"

namespace FrustumCulling{
    bool half_space_culling(std::pair<int, int> chunk_pos, Vec3 player_pos, Vec3 player_ray){
        const float CHUNK_HEIGHT = 256.0f;
        float minX = chunk_pos.first * 16.0f;
        float maxX = minX + 16.0f;
        float minZ = chunk_pos.second * 16.0f;
        float maxZ = minZ + 16.0f;
        float minY = 0;
        float maxY = CHUNK_HEIGHT;

        // maximize dot product
        float bestX = (player_ray.a[0] >= 0) ? maxX : minX;
        float bestY = (player_ray.a[1] >= 0) ? maxY : minY;
        float bestZ = (player_ray.a[2] >= 0) ? maxZ : minZ;
        
        Vec3 lmao{{bestX, bestY, bestZ}};

        return (lmao - player_pos).dot(player_ray) >= 0;
    }

    bool is_not_behind(std::pair<int,int> chunk_pos, Player player){
        Vec3 player_pos{{player.x, player.y, player.z}};

        float sy = std::sin(player.yaw), cy = std::cos(player.yaw);
        float sp = std::sin(player.pitch), cp = std::cos(player.pitch);
        Vec3 player_ray{{sy * cp, sp, cy * cp}};

        return half_space_culling(chunk_pos, player_pos, player_ray);
    }
    bool is_not_up(std::pair<int,int> chunk_pos, Player player){
        // rotate down then cull behind
        Vec3 player_pos{{player.x, player.y, player.z}};
        float p = player.pitch - (LKMath::PI / 2 - std::atan(player.fovY));

        float sy = std::sin(player.yaw), cy = std::cos(player.yaw);
        float sp = std::sin(p), cp = std::cos(p);
        Vec3 player_ray{{sy * cp, sp, cy * cp}};

        return half_space_culling(chunk_pos, player_pos, player_ray);
    }
    bool is_not_down(std::pair<int,int> chunk_pos, Player player){
        // rotate up then cull behind
        Vec3 player_pos{{player.x, player.y, player.z}};
        float p = player.pitch + (LKMath::PI / 2 - std::atan(player.fovY));

        float sy = std::sin(player.yaw), cy = std::cos(player.yaw);
        float sp = std::sin(p), cp = std::cos(p);
        Vec3 player_ray{{sy * cp, sp, cy * cp}};

        return half_space_culling(chunk_pos, player_pos, player_ray);
    }
    bool is_not_left(std::pair<int,int> chunk_pos, Player player){
        // rotate right then cull behind
        Vec3 player_pos{{player.x, player.y, player.z}};
        float p = player.pitch;
        float sy = std::sin(player.yaw), cy = std::cos(player.yaw);
        float sp = std::sin(p), cp = std::cos(p);
        Vec3 ray{{sy * cp, sp, cy * cp}};
        Vec3 R{{cy, 0, -sy}};
        Vec3 normal = (ray * player.fovX + R);
        return half_space_culling(chunk_pos, player_pos, normal);
    }
    bool is_not_right(std::pair<int,int> chunk_pos, Player player){
        // rotate right then cull behind
        Vec3 player_pos{{player.x, player.y, player.z}};
        float p = player.pitch;
        float sy = std::sin(player.yaw), cy = std::cos(player.yaw);
        float sp = std::sin(p), cp = std::cos(p);
        Vec3 ray{{sy * cp, sp, cy * cp}};
        Vec3 L{{-cy, 0, sy}};
        Vec3 normal = (ray * player.fovX + L);
        return half_space_culling(chunk_pos, player_pos, normal);
    }
    bool can_render(std::pair<int, int> chunk_pos, Player player){
        if (!is_not_behind(chunk_pos, player)) return false;
        if (!is_not_up(chunk_pos, player)) return false;
        if (!is_not_down(chunk_pos, player)) return false;
        if (!is_not_left(chunk_pos, player)) return false;
        if (!is_not_right(chunk_pos, player)) return false;


        return true;
    }
}

#endif