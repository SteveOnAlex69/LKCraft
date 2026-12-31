#ifndef ITEM_INFO_ONCE
#define ITEM_INFO_ONCE

#include "helper/math_functions.hpp"

enum ItemType: uint8_t{
    NONE = 0, PLACEABLE = 1  
};

enum PlaceableItem: uint8_t{
    NO_BLOCK = 0, STONE_BLOCK = 1, DIRT_BLOCK = 2, GRASS_BLOCK = 3,
    OAK_PLANK_BLOCK = 4, OAK_LOG_BLOCK = 5,
    BEDROCK_BLOCK = 6, 
    COAL_ORE_BLOCK = 7, IRON_ORE_BLOCK = 8, COPPER_ORE_BLOCK = 9, REDSTONE_ORE_BLOCK = 10, LAPIS_ORE_BLOCK = 11, EMERALD_ORE_BLOCK = 12, DIAMOND_ORE_BLOCK = 13
};

struct Item{
    ItemType item_type;
    uint8_t item_idx;

    Item(ItemType t = NONE, uint8_t idx = 0): item_type(t), item_idx(idx){

    }
};

#endif