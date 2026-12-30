#ifndef CHUNK_ONCE
#define CHUNK_ONCE

#include "global/block_info.hpp"
#include "global/face.hpp"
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

    Block get_block(int x, int y, int z){
        if (x < 0 || y < 0 || z < 0) return AIR;
        if (x >= BX || y >= BY || z >= BZ) return AIR;
        return blocks[x][y][z];
    }

    // temporary, will prolly refactor later
    std::vector<std::array<unsigned int, 5>> get_drawable_faces(){
        std::vector<std::array<unsigned int, 5>> ans;
        for(unsigned int i = 0; i < BX; ++i)
        for(unsigned int j = 0; j < BY; ++j)
        for(unsigned int k = 0; k < BZ; ++k) if (blocks[i][j][k] != AIR) {
            unsigned int mask = 0;
            for(unsigned int f = 0; f < 6; ++f){
                std::array<int, 3> norm = FaceInfo::get_normal_raw((Face)f);
                if (get_block(i + norm[0], j + norm[1], k + norm[2]) == AIR){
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