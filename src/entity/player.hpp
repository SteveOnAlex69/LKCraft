#ifndef PLAYER_ONCE
#define PLAYER_ONCE

#include "entity.hpp"
#include "item/item.hpp"
#include <cassert>

struct Player: public Entity{
    static const int HOTBAR_SLOT = 9;
    static const int INVENTORY_ROW = 4;

    float fovX = 1, fovY = 1;
    int holding_slot = 0;
    std::pair<int, Vec3> looking_block = std::make_pair(-1, Vec3{{0, 0, 0}});

    Item inventory[HOTBAR_SLOT * INVENTORY_ROW];

    Player(): Entity(){
    }
    Player(float _x, float _y, float _z, float _yaw, float _pitch): 
        Entity(_x, _y, _z, _yaw, _pitch){
    }

    void scale_up_fov(float v){
        fovX *= v;
        fovY *= v;
    }

    // how should the outside world transform wrt the player
    Matrix4 get_extrinsic_matrix() const {
        Matrix4 translation{{
            1, 0, 0, -x,
            0, 1, 0, -y,
            0, 0, 1, -z,
            0, 0, 0, 1
        }};

        float c = std::cos(yaw), s = std::sin(yaw);
        Matrix4 rotate_yaw{{
            c, 0, -s, 0,
            0, 1, 0, 0,
            s, 0, c, 0,
            0, 0, 0, 1
        }};

        c = std::cos(pitch), s = std::sin(pitch);
        Matrix4 rotate_pitch{{
            1, 0, 0, 0,
            0, c, -s, 0,
            0, s, c, 0,
            0, 0, 0, 1
        }};

        Matrix4 sweet_fox{{
            1 / fovX, 0, 0, 0,
            0, 1 / fovY, 0, 0,
            0, 0, 1, 0,
            0, 0, 0, 1
        }};

        Matrix4 ans = sweet_fox * rotate_pitch * rotate_yaw * translation;
        return ans;
    }

    bool switch_to_slot(int x){
        if (x >= 0 && x < HOTBAR_SLOT && x != holding_slot) {
            holding_slot = x;
            return true;
        }
        return false;
    }
    void front_scroll(){
        holding_slot = (holding_slot + 1) % HOTBAR_SLOT;
    }
    void back_scroll(){
        holding_slot = (holding_slot + HOTBAR_SLOT - 1) % HOTBAR_SLOT;
    }

    int get_holding_slot(){return holding_slot;}

    void set_inventory_slot(int slot, Item item){
        assert(slot >= 0 && slot < INVENTORY_ROW * HOTBAR_SLOT && "Slot out of bound");
        inventory[slot] = item;
    }

    Item get_inventory_slot(int slot){
        assert(slot >= 0 && slot < INVENTORY_ROW * HOTBAR_SLOT && "Slot out of bound");
        return inventory[slot];
    }
};

#endif