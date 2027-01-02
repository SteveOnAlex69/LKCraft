#ifndef CHUNK_ONCE
#define CHUNK_ONCE

#include "block/block_info.hpp"
#include <vector>

// consist of 16 x 256 x 16 blocks
struct Chunk{ 
    static const int BX = 16, BY = 256, BZ = 16;
    Block blocks[BX][BY][BZ];
    
    Chunk(){
        for(int i = 0; i < BX; ++i)
        for(int j = 0; j < BY; ++j)
        for(int k = 0; k < BZ; ++k) blocks[i][j][k] = AIR;
    }

    void set_block(int x, int y, int z, Block bl){
        blocks[x][y][z] = bl;
    }

    bool is_outside_chunk(int x, int y, int z){
        if (x < 0 || y < 0 || z < 0) return 1;
        if (x >= BX || y >= BY || z >= BZ) return 1;
        return 0;
    }

    Block get_block(int x, int y, int z){
        if (is_outside_chunk(x, y, z)) return AIR;
        return blocks[x][y][z];
    }

    // temporary, will prolly refactor later
    std::vector<std::array<unsigned int, 5>> get_solid_drawable_faces(){
        std::vector<std::array<unsigned int, 5>> ans;
        for(unsigned int i = 0; i < BX; ++i)
        for(unsigned int j = 0; j < BY; ++j)
        for(unsigned int k = 0; k < BZ; ++k) if (BlockInfo::isTransparent(get_block(i, j, k)) == 0) {
            unsigned int mask = 0;
            for(unsigned int f = 0; f < 6; ++f){
                std::array<int, 3> norm = FaceInfo::get_normal_raw((Face)f);
                if (BlockInfo::isTransparent(get_block(i + norm[0], j + norm[1], k + norm[2]))){
                    mask += (1LL << (f));
                }
            } 

            if (mask){
                ans.push_back({{i, j, k, (unsigned int) blocks[i][j][k], mask}});
            }
        } 
        return ans;
    }

    
    std::vector<std::array<unsigned int, 5>> get_transparent_drawable_faces(){
        std::vector<std::array<unsigned int, 5>> ans;
        for(unsigned int i = 0; i < BX; ++i)
        for(unsigned int j = 0; j < BY; ++j)
        for(unsigned int k = 0; k < BZ; ++k) if (get_block(i, j, k) != AIR) {
            if (BlockInfo::isTransparent(get_block(i, j, k)) == 0) continue;
            unsigned int mask = 0;
            for(unsigned int f = 0; f < 6; ++f){
                std::array<int, 3> norm = FaceInfo::get_normal_raw((Face)f);
                if (is_outside_chunk(i + norm[0], j + norm[1], k + norm[2])) continue;
                Block cur = get_block(i + norm[0], j + norm[1], k + norm[2]);
                if (cur == AIR){
                    mask += (1LL << (f));
                }
            } 

            if (mask){
                ans.push_back({{i, j, k, (unsigned int) blocks[i][j][k], mask}});
            }
        } 
        return ans;
    }
};

#endif