#ifndef BLOCK_INFO_ONCE
#define BLOCK_INFO_ONCE

#include "face.hpp"

enum Block: uint8_t{
    AIR = 0, STONE = 1, DIRT = 2, GRASS = 3,
    OAK_PLANK = 4, OAK_LOG = 5,
    BEDROCK = 6, 
    COAL_ORE = 7, IRON_ORE = 8, COPPER_ORE = 9, REDSTONE_ORE = 10, LAPIS_ORE = 11, EMERALD_ORE = 12, DIAMOND_ORE = 13, 
    OAK_LEAF = 14, WATER = 15
};

namespace BlockInfo{
    uint8_t textureId[] = {
        0, 0, 0, 0, 0, 0, 1, // AIR
        1, 1, 1, 1, 1, 1, 0, // STONE
        2, 2, 2, 2, 2, 2, 0, // DIRT
        3, 3, 2, 4, 3, 3, 0, // GRASS
        5, 5, 5, 5, 5, 5, 0, // OAK PLANK
        6, 6, 7, 7, 6, 6, 0, // OAK LOG
        8, 8, 8, 8, 8, 8, 0, // BEDROCK
        9, 9, 9, 9, 9, 9, 0, // COAL ORE
        10, 10, 10, 10, 10, 10, 0, // IRON ORE
        11, 11, 11, 11, 11, 11, 0, // COPPER ORE
        12, 12, 12, 12, 12, 12, 0, // REDSTONE ORE
        13, 13, 13, 13, 13, 13, 0, // LAPIS ORE
        14, 14, 14, 14, 14, 14, 0, // EMERALD ORE
        15, 15, 15, 15, 15, 15, 0, // DIAMOND ORE
        16, 16, 16, 16, 16, 16, 1, // OAK LEAF
        17, 17, 17, 17, 17, 17, 1 // WATER
    };

    Vec3 block_dim[] = {
        Vec3{{1.0f, 1.0f, 1.0f}}, 
        Vec3{{1.0f, 1.0f, 1.0f}},
        Vec3{{1.0f, 1.0f, 1.0f}},
        Vec3{{1.0f, 1.0f, 1.0f}},
        Vec3{{1.0f, 1.0f, 1.0f}}, 
        Vec3{{1.0f, 1.0f, 1.0f}},
        Vec3{{1.0f, 1.0f, 1.0f}},
        Vec3{{1.0f, 1.0f, 1.0f}},
        Vec3{{1.0f, 1.0f, 1.0f}}, 
        Vec3{{1.0f, 1.0f, 1.0f}},
        Vec3{{1.0f, 1.0f, 1.0f}},
        Vec3{{1.0f, 1.0f, 1.0f}},
        Vec3{{1.0f, 1.0f, 1.0f}}, 
        Vec3{{1.0f, 1.0f, 1.0f}},
        Vec3{{1.0f, 1.0f, 1.0f}},
        Vec3{{1.0f, 0.75f, 1.0f}}
    };
    std::pair<Block, float> block_alpha[] = {
        {AIR, 0.0f},
        {OAK_LEAF, 0.9f},
        {WATER, 0.5f}
    };

    uint8_t get_texture_id(Block block, Face f){
        int id = (int) block * 7 + (int) f;
        return textureId[id];
    }

    uint8_t isTransparent(Block block){
        int id = (int) block * 7 + 6;
        return textureId[id];
    }

    float get_alpha(Block block){
        if (isTransparent(block)) {
            for(auto i: block_alpha) if (i.first == block)
                return i.second;
            assert(false && "Block doesn't exist"); 
        }
        return 1.0f;
    }

    Vec3 get_block_dim(Block block){
        return block_dim[(int) block];
    }
}

#endif