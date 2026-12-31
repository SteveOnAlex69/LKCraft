#ifndef GUI_ONCE
#define GUI_ONCE

#include "global/app.hpp"
#include "entity/player.hpp"
#include "mesh/mesh.hpp"

struct Gui{
    Mesh produce_cross(App& app_data){
        const float CROSS_SIZE = 24.0f;
        
        std::vector<float> vertices;
        std::vector<float> UV;
        std::vector<unsigned int> order;
        unsigned int cnt = 0;
        
        Vec2 pos{{CROSS_SIZE / app_data.WIDTH, CROSS_SIZE / app_data.HEIGHT}};
        for(int mask = 0; mask < 4; ++mask){
            float x = -pos.x(), y = -pos.y();
            if (mask % 2) x *= -1;
            if (mask % 4 >= 2) y *= -1;
            vertices.push_back(x); vertices.push_back(y);

            std::pair<float, float> p = app_data.get_UV(0, mask);
            UV.push_back(p.first);
            UV.push_back(p.second);
            UV.push_back(1);
        }
        order.push_back(0);
        order.push_back(1);
        order.push_back(2);
        order.push_back(3);
        order.push_back(2);
        order.push_back(1);
        
        Mesh ans = Mesh(order, app_data.shader2D, app_data.gui_atlas);
        ans.add_vbo(2, vertices);
        ans.add_vbo(3, UV);
        return ans;
    }

    Mesh produce_hotbar(App& app_data, Player player){
        const float SLOT_SIZE = 100.0f;
        const float LIFT = 16.0f;
        
        std::vector<float> vertices, UV;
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
                UV.push_back(p.first);
                UV.push_back(p.second);
                UV.push_back(1);
            }
            order.push_back(cnt);
            order.push_back(cnt + 1);
            order.push_back(cnt + 2);
            order.push_back(cnt + 3);
            order.push_back(cnt + 2);
            order.push_back(cnt + 1);

            cnt += 4;
        }
        
        Mesh ans = Mesh(order, app_data.shader2D, app_data.gui_atlas);
        ans.add_vbo(2, vertices);
        ans.add_vbo(3, UV);
        return ans;
    }

    Mesh produce_hotbar_item(App& app_data, Player player){
        const float SLOT_SIZE = 100.0f;
        const float LIFT = 16.0f;
        const float BLOCK_SIZE = 40.0f;
        
        std::vector<float> vertices, UV;
        std::vector<unsigned int> order;
        unsigned int cnt = 0;
        
        Vec2 vertical_offset{{0, -1 + LIFT / app_data.HEIGHT}};
        Vec2 sz{{SLOT_SIZE / app_data.WIDTH, SLOT_SIZE / app_data.HEIGHT}};

        Vec2 flair[7];
        flair[0] = Vec2{{0, -1}};
        for(int i = 1; i < 6; ++i)
            flair[i] = rotate(flair[0], i * LKMath::PI / 3);
        for(int i = 0; i < 6; ++i) 
            flair[i] = Vec2{{flair[i].x() * BLOCK_SIZE / app_data.WIDTH, flair[i].y() * BLOCK_SIZE / app_data.HEIGHT}};
        flair[6] = flair[0];

        for(int it = 0; it < player.HOTBAR_SLOT; ++it){
            Vec2 pos = vertical_offset - Vec2{{sz.x() * (0.5f * player.HOTBAR_SLOT - it), 0}};
            Vec2 center = pos + sz * 0.5f;
            Item cur = player.get_inventory_slot(it);
            if (cur.item_type == PLACEABLE){
                Block block_idx = (Block) cur.item_idx;

                for(int f = 1; f < 6; f += 2){
                    std::vector<Vec2> face_points = {
                        center,
                        center + flair[f-1],
                        center + flair[f+1],
                        center + flair[f]
                    };

                    std::array<unsigned int, 4> perm = {{0, 1, 2, 3}};
                    if (f == 5){
                        perm = {{2, 3, 0, 1}};
                    }
                    if (f == 1){
                        perm = {{2, 0, 3, 1}};
                    }
                    for(int mask = 0; mask < 4; ++mask){
                        float x = face_points[mask].x(), y = face_points[mask].y();
                        vertices.push_back(x); vertices.push_back(y);

                        int cur_tex = BlockInfo::get_texture_id(block_idx, (Face) f);

                        std::pair<float, float> p = app_data.get_UV(cur_tex, perm[mask]);
                        UV.push_back(p.first);
                        UV.push_back(p.second);

                        //UV.push_back(FaceInfo::face_color[f]);
                        if (f == 1) UV.push_back(0.4);
                        if (f == 3) UV.push_back(1);
                        if (f == 5) UV.push_back(0.7);
                    }
                    order.push_back(cnt);
                    order.push_back(cnt + 1);
                    order.push_back(cnt + 2);
                    order.push_back(cnt + 3);
                    order.push_back(cnt + 2);
                    order.push_back(cnt + 1);

                    cnt += 4;
                }
            }

        }
        
        Mesh ans = Mesh(order, app_data.shader2D, app_data.atlas);
        ans.add_vbo(2, vertices);
        ans.add_vbo(3, UV);
        return ans;
    }

    std::vector<Mesh> produce_gui_mesh(App& app_data, Player player){
        std::vector<Mesh> ans;
        ans.push_back(produce_cross(app_data));
        ans.push_back(produce_hotbar(app_data, player));
        ans.push_back(produce_hotbar_item(app_data, player));
        return ans;
    }  
};

#endif 