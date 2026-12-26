#ifndef WORLD_HPP
#define WORLD_HPP

#include "entity/entity.hpp"
#include "chunk_mesh.hpp"
#include "helper/rngesus.hpp"
#include <map>
#include <algorithm>

// consist of 16 x 256 x 16 blocks
struct World{
    /// load the world slowly on purpose
    float lazy_factor = 0.2;
    std::map<std::pair<int,int>, std::shared_ptr<ChunkMesh>> mp;

    int get_chunk(float x){
        if (x >= 0) return (int) x / 16;
        return -ceil(-x / 16);
    }

    std::pair<int,int> get_chunk(float x, float z){
        return std::make_pair(get_chunk(x), get_chunk(z));
    }

    void set_lazy_factor(float lazy){
        lazy_factor = lazy;
    }
    
    void set_block(int x, int y, int z, Block bl){
        std::pair<int,int> chunk_pos = get_chunk(x, z);
        if (!mp.count(chunk_pos))
            generate_chunk(chunk_pos);
        mp[chunk_pos] -> set_block(x - chunk_pos.first * 16, y, z - chunk_pos.second * 16, bl);
    }
    Block get_block(int x, int y, int z){
        std::pair<int,int> chunk_pos = get_chunk(x, z);
        if (!mp.count(chunk_pos))
            return AIR;
        return mp[chunk_pos] -> get_block(x - chunk_pos.first * 16, y, z - chunk_pos.second * 16);
    }

    void generate_chunk(std::pair<int,int> chunk_pos){
        auto cur = std::make_shared<ChunkMesh>(chunk_pos);
        mp[chunk_pos] = cur;

        for(int x = 0; x < 16; ++x)
        for(int z = 0; z < 16; ++z){
            int lim = x + z + 30;
            for(int y = 0; y < lim - 3; ++y)
                cur -> set_block(x, y, z, STONE); 
            for(int y = lim - 3; y < lim - 1; ++y)
                cur -> set_block(x, y, z, DIRT);
            for(int y = lim - 1; y < lim; ++y)
                cur -> set_block(x, y, z, GRASS);
        }
    }

    Mesh get_mesh(App &app_data, std::pair<int, int> chunk_pos){
        Mesh empty;
        if (mp.count(chunk_pos) == 0) return empty;
        return mp[chunk_pos] -> get_mesh(app_data);
    }

    bool can_render(std::pair<int, int> chunk_pos, Vec3 player_pos, Vec3 player_ray){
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

    std::vector<Mesh> get_meshes_radius(App &app_data, Entity player, int r){
        std::pair<int,int> chunk_pos = get_chunk(player.x, player.z);
        Vec3 player_pos{{player.x, player.y, player.z}};

        float sy = std::sin(player.yaw), cy = std::cos(player.yaw);
        float sp = std::sin(player.pitch), cp = std::cos(player.pitch);
        Vec3 player_ray{{sy * cp, sp, cy * cp}};

        std::vector<std::pair<int,int>> bruh;
        for(int i = -r; i <= r; ++i) 
        for(int j = -r; j <= r; ++j) 
            bruh.push_back({i, j});
        
        std::sort(bruh.begin(), bruh.end(), [](std::pair<int, int> x, std::pair<int, int> y){
            return std::abs(x.first) + std::abs(x.second) < std::abs(y.first) + std::abs(y.second);
        });

        std::vector<Mesh> ans;
        int dirty_chunk = 0;
        bool accept_generate = Rngesus::randFloat(0, 1) <= lazy_factor - dirty_chunk;

        for(std::pair<int,int> p: bruh){
            if (!can_render({chunk_pos.first + p.first, chunk_pos.second + p.second}, player_pos, player_ray))
                continue;

            std::pair<int,int> mf = {chunk_pos.first + p.first, chunk_pos.second + p.second};
            if (accept_generate && mp.count(mf) == 0){
                dirty_chunk++;
                accept_generate = Rngesus::randFloat(0, 1) <= lazy_factor - dirty_chunk;
                generate_chunk(mf);
            }
            if (mp.count(mf))
                ans.push_back(get_mesh(app_data, mf));
        } 
        return ans;
    }
};

#endif