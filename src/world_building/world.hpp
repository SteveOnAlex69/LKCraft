#ifndef WORLD_HPP
#define WORLD_HPP

#include "entity/entity.hpp"
#include "chunk_mesh.hpp"
#include "helper/rngesus.hpp"
#include <map>
#include <algorithm>

#include "helper/fake_map.hpp"

// consist of 16 x 256 x 16 blocks
struct World{
    /// load the world slowly on purpose
    float lazy_factor = 1;

    // super chunk
    std::map<std::pair<int,int>, FakeMap<ChunkMesh>> mp;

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
    
    // void set_block(int x, int y, int z, Block bl){
    //     std::pair<int,int> chunk_pos = get_chunk(x, z);
    //     if (!mp.count(chunk_pos))
    //         generate_chunk(chunk_pos);
    //     mp[chunk_pos] -> set_block(x - chunk_pos.first * 16, y, z - chunk_pos.second * 16, bl);
    // }
    // Block get_block(int x, int y, int z){
    //     std::pair<int,int> chunk_pos = get_chunk(x, z);
    //     if (!mp.count(chunk_pos))
    //         return AIR;
    //     return mp[chunk_pos] -> get_block(x - chunk_pos.first * 16, y, z - chunk_pos.second * 16);
    // }

    ChunkMesh* generate_chunk(std::pair<int,int> chunk_pos){
        auto cur = new ChunkMesh(chunk_pos);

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
        
        return cur;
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

        std::pair<int, int> super_chunk_pos = get_chunk(chunk_pos.first, chunk_pos.second);
        int _r = (r + 15) / 16;
        std::vector<std::pair<int,int>> bruh;
        for(int i = -r; i <= r; ++i) 
        for(int j = -r; j <= r; ++j) 
            bruh.push_back({i, j});
        
        std::sort(bruh.begin(), bruh.end(), [](std::pair<int, int> x, std::pair<int, int> y){
            return std::abs(x.first) + std::abs(x.second) < std::abs(y.first) + std::abs(y.second);
        });
        int m = _r * 2 + 1;
        std::vector<FakeMap<ChunkMesh>*> son_mex(m * m, nullptr);
        for(int i = -_r; i <= _r; ++i)
        for(int j = -_r; j <= _r; ++j) {
            int idx = (i + _r) * m + (j + _r);
            std::pair<int, int> pos = {super_chunk_pos.first + i, super_chunk_pos.second + j};
            son_mex[idx] = &mp[pos];
        }        

        std::vector<Mesh> ans;
        int dirty_chunk = 0;
        bool accept_generate = Rngesus::randFloat(0, 1) <= lazy_factor - dirty_chunk;

        for(std::pair<int,int> p: bruh){
            std::pair<int,int> cur_chunk = {chunk_pos.first + p.first, chunk_pos.second + p.second};
            std::pair<int,int> super_cur_chunk = get_chunk(cur_chunk.first, cur_chunk.second);
            int super_cur_x = super_cur_chunk.first - super_chunk_pos.first + _r;
            int super_cur_y = super_cur_chunk.second - super_chunk_pos.second + _r;
            int idx = super_cur_x * m + super_cur_y;
            
            FakeMap<ChunkMesh>* cur = son_mex[idx];
            if (!can_render(cur_chunk, player_pos, player_ray))
                continue;

            int _x = cur_chunk.first & 15, _z = cur_chunk.second & 15;
            std::pair<int,int> mf = {chunk_pos.first + p.first, chunk_pos.second + p.second};
            if (accept_generate && cur -> get(_x, _z) == nullptr){
                dirty_chunk++;
                accept_generate = Rngesus::randFloat(0, 1) <= lazy_factor - dirty_chunk;
                cur -> set(_x, _z, generate_chunk(mf));
            }
            if (cur -> get(_x, _z) != nullptr)
                ans.push_back(cur -> get(_x, _z) -> get_mesh(app_data));
        }
        return ans;
    }
};

#endif