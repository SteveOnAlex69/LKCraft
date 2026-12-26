#ifndef BLOCK_INFO_ONCE
#define BLOCK_INFO_ONCE

#include "face.hpp"

enum Block: uint8_t{
    AIR = 0, STONE = 1, DIRT = 2, GRASS = 3
};

namespace BlockInfo{
    uint8_t textureId[] = {
        0, 0, 0, 0, 0, 0, // AIR
        1, 1, 1, 1, 1, 1, // STONE
        2, 2, 2, 2, 2, 2, // DIRT
        3, 3, 2, 4, 3, 3 // GRASS
    };

    uint8_t get_texture_id(Block block, Face f){
        int id = (int) block * 6 + (int) f;
        return textureId[id];
    }
}

#endif