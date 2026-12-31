#ifndef BLOCK_INFO_ONCE
#define BLOCK_INFO_ONCE

#include "face.hpp"

enum Block: uint8_t{
    AIR = 0, STONE = 1, DIRT = 2, GRASS = 3,
    OAK_PLANK = 4, OAK_LOG = 5,
    BEDROCK = 6, 
    COAL_ORE = 7, IRON_ORE = 8, COPPER_ORE = 9, REDSTONE_ORE = 10, LAPIS_ORE = 11, EMERALD_ORE = 12, DIAMOND_ORE = 13
};

namespace BlockInfo{
    uint8_t textureId[] = {
        0, 0, 0, 0, 0, 0, // AIR
        1, 1, 1, 1, 1, 1, // STONE
        2, 2, 2, 2, 2, 2, // DIRT
        3, 3, 2, 4, 3, 3, // GRASS
        5, 5, 5, 5, 5, 5, // OAK PLANK
        6, 6, 7, 7, 6, 6, // OAK LOG
        8, 8, 8, 8, 8, 8, // BEDROCK
        9, 9, 9, 9, 9, 9, // COAL ORE
        10, 10, 10, 10, 10, 10, // IRON ORE
        11, 11, 11, 11, 11, 11, // COPPER ORE
        12, 12, 12, 12, 12, 12, // REDSTONE ORE
        13, 13, 13, 13, 13, 13, // LAPIS ORE
        14, 14, 14, 14, 14, 14, // EMERALD ORE
        15, 15, 15, 15, 15, 15 // DIAMOND ORE
    };

    uint8_t get_texture_id(Block block, Face f){
        int id = (int) block * 6 + (int) f;
        return textureId[id];
    }
}

#endif