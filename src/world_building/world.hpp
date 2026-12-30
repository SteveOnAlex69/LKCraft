#ifndef WORLD_HPP
#define WORLD_HPP

#include "frustum_culling.hpp"
#include "entity/player.hpp"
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

    int get_chunk(float x) const{
        if (x >= 0) return (int) x / 16;
        return -ceil(-x / 16);
    }
    int get_chunk(int x) const{
        if (x >= 0) return x / 16;
        return (x - 15) / 16;
    }

    std::pair<int,int> get_chunk(float x, float z) const {
        return std::make_pair(get_chunk(x), get_chunk(z));
    }

    std::pair<int,int> get_chunk(int x, int z) const{
        return std::make_pair(get_chunk(x), get_chunk(z));
    }

    std::pair<int,int> get_chunk(std::pair<int, int> p){
        return get_chunk(p.first, p.second);
    }

    void set_lazy_factor(float lazy){
        lazy_factor = lazy;
    }
    
    void set_block(int x, int y, int z, Block bl){
        std::pair<int,int> chunk_pos = get_chunk(x, z);
        std::pair<int,int> super_chunk_pos = get_chunk(chunk_pos);
        FakeMap<ChunkMesh> &cur = mp[super_chunk_pos];

        if (cur.get(chunk_pos.first & 15, chunk_pos.second & 15) == nullptr){
            cur.set(chunk_pos.first & 15, chunk_pos.second & 15, generate_chunk(chunk_pos));
        }

        cur.get(chunk_pos.first & 15, chunk_pos.second & 15) 
            -> set_block(x & 15, y, z & 15, bl);
    }
    Block get_block(int x, int y, int z) {
        std::pair<int,int> chunk_pos = get_chunk(x, z);
        std::pair<int,int> super_chunk_pos = get_chunk(chunk_pos);
        FakeMap<ChunkMesh> &cur = mp[super_chunk_pos];

        if (cur.get(chunk_pos.first & 15, chunk_pos.second & 15) == nullptr)
            return AIR;

        return cur.get(chunk_pos.first & 15, chunk_pos.second & 15) 
            -> get_block(x & 15, y, z & 15);
    }

    ChunkMesh* generate_chunk(std::pair<int,int> chunk_pos){
        auto cur = new ChunkMesh(chunk_pos);
        return cur;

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

    std::vector<Mesh> get_meshes_radius(App &app_data, Player player, int r){
        std::pair<int,int> chunk_pos = get_chunk(player.x, player.z);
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
            if (!FrustumCulling::can_render(cur_chunk, player))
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