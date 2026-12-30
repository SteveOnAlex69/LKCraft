#ifndef GUI_ONCE
#define GUI_ONCE

#include "global/app.hpp"
#include "entity/player.hpp"
#include "mesh/mesh.hpp"

struct Gui{
    Mesh produce_cross(App& app_data){
        const float CROSS_SIZE = 24.0f;
        
        std::vector<float> vertices;
        std::vector<unsigned int> order;
        unsigned int cnt = 0;
        
        Vec2 pos{{CROSS_SIZE / app_data.WIDTH, CROSS_SIZE / app_data.HEIGHT}};
        for(int mask = 0; mask < 4; ++mask){
            float x = -pos.x(), y = -pos.y();
            if (mask % 2) x *= -1;
            if (mask % 4 >= 2) y *= -1;
            vertices.push_back(x); vertices.push_back(y);

            std::pair<float, float> p = app_data.get_UV(0, mask);
            vertices.push_back(p.first);
            vertices.push_back(p.second);
        }
        order.push_back(0);
        order.push_back(1);
        order.push_back(2);
        order.push_back(3);
        order.push_back(2);
        order.push_back(1);
        
        Mesh ans = Mesh(order);
        ans.add_vbo(4, vertices);
        return ans;
    }

    Mesh produce_hotbar(App& app_data, Player player){
        const float SLOT_SIZE = 100.0f;
        const float LIFT = 16.0f;
        
        std::vector<float> vertices;
        std::vector<unsigned int> order;
        unsigned int cnt = 0;
        
        Vec2 vertical_offset{{0, -1 + LIFT / app_data.HEIGHT}};
        Vec2 sz{{SLOT_SIZE / app_data.WIDTH, SLOT_SIZE / app_data.HEIGHT}};

        for(int it = 0; it < player.HOTBAR_SLOT; ++it){
            Vec2 pos = vertical_offset - Vec2{{sz.x() * (0.5f * player.HOTBAR_SLOT - it), 0}};
            for(int mask = 0; mask < 4; ++mask){
                float x = pos.x(), y = pos.y();
                if (mask % 2) x += sz.x();
                if (mask % 4 >= 2) y += sz.y();
                vertices.push_back(x); vertices.push_back(y);

                int cur_tex = 1;
                if (it == player.get_holding_slot()) cur_tex++;
                std::pair<float, float> p = app_data.get_UV(cur_tex, mask);
                vertices.push_back(p.first);
                vertices.push_back(p.second);
            }
            order.push_back(cnt);
            order.push_back(cnt + 1);
            order.push_back(cnt + 2);
            order.push_back(cnt + 3);
            order.push_back(cnt + 2);
            order.push_back(cnt + 1);

            cnt += 4;
        }
        
        Mesh ans = Mesh(order);
        ans.add_vbo(4, vertices);
        return ans;
    }

    std::vector<Mesh> produce_gui_mesh(App& app_data, Player player){
        std::vector<Mesh> ans;
        ans.push_back(produce_cross(app_data));
        ans.push_back(produce_hotbar(app_data, player));
        return ans;
    }  
};

#endif 