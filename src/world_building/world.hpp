#ifndef WORLD_HPP
#define WORLD_HPP

#include "chunk_mesh.hpp"
#include "helper/rngesus.hpp"
#include <map>
#include <algorithm>

// consist of 16 x 256 x 16 blocks
struct World{
    /// load the world slowly on purpose
    float lazy_factor = 0.1;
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
            int lim = x + z + 40;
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

    std::vector<Mesh> get_meshes_radius(App &app_data, std::pair<int, int> chunk_pos, int r){
        std::vector<std::pair<int,int>> bruh;
        for(int i = -r; i <= r; ++i) 
        for(int j = -r; j <= r; ++j) 
            bruh.push_back({i, j});
        
        std::sort(bruh.begin(), bruh.end(), [](std::pair<int, int> x, std::pair<int, int> y){
            return std::abs(x.first) + std::abs(x.second) < std::abs(y.first) + std::abs(y.second);
        });

        std::vector<Mesh> ans;
        int dirty_chunk = 0;
        for(std::pair<int,int> p: bruh){
            std::pair<int,int> mf = {chunk_pos.first + p.first, chunk_pos.second + p.second};
            if (mp.count(mf) == 0 && Rngesus::randFloat(0, 1) <= lazy_factor - dirty_chunk){
                dirty_chunk++;
                generate_chunk(mf);
            }
            if (mp.count(mf))
                ans.push_back(get_mesh(app_data, mf));
        } 
        return ans;
    }

    
};

#endif