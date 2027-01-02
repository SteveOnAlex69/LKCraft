#ifndef CHUNK_MESH_ONCE
#define CHUNK_MESH_ONCE

#include "global/app.hpp"
#include "chunk.hpp"
#include "mesh/mesh.hpp"
#include "cube.hpp"
#include <memory>

// consist of 16 x 256 x 16 blocks
struct ChunkMesh{
    std::pair<int,int> chunk_pos;
    std::shared_ptr<Chunk> cunk;
    Mesh chunk_mesh;
    bool dirty;
    std::pair<int, Vec3> highlighted_face;

    ChunkMesh(){
        chunk_pos = {0, 0};
        cunk = nullptr;
        dirty = true;
        highlighted_face = std::pair(-1, Vec3{{0, 0, 0}});
    }

    ChunkMesh(std::pair<int,int> pos){
        chunk_pos = pos;
        cunk = std::make_shared<Chunk>();
        dirty = true;
    }

    void set_block(int x, int y, int z, Block bl){
        cunk -> set_block(x, y, z, bl);
        dirty = true;
    }
    Block get_block(int x, int y, int z){
        return cunk -> get_block(x, y, z);
    }

    bool is_in_chunk(Player &player){
        if (player.looking_block.first == -1) return false;
        Vec3 current_block = player.looking_block.second;
        if(LKMath::inClosedRange(chunk_pos.first * 16, chunk_pos.first * 16 + 16, current_block.x())
            && LKMath::inClosedRange(chunk_pos.second* 16, chunk_pos.second* 16 + 16, current_block.z()))
            return true;
        else return false;
    }

    void update_highlighted_block(Player &player){
        std::pair<int, Vec3> cur = (is_in_chunk(player)) ? player.looking_block : 
            std::make_pair(-1, Vec3{{}});
        if (cur != highlighted_face){
            highlighted_face = cur;
            dirty = true;
        }
    }

    void calculate_mesh(App &app_data, Player &player){
        update_highlighted_block(player);
        if (dirty == false) return;
        dirty = false;
        
        std::vector<float> vertices, color;
        std::vector<unsigned int> order;
        unsigned int cnt = 0;
        std::vector<std::array<unsigned int, 5>> faces = cunk -> get_solid_drawable_faces();
        std::vector<std::array<unsigned int, 5>> transparent_faces = cunk -> get_transparent_drawable_faces();
        for(auto face: transparent_faces) faces.push_back(face);
        
        auto GETBIT = [](int x, int y){return (x >> y) & 1;};
        for(auto i: faces){
            int x = i[0] + chunk_pos.first * 16, y = i[1], z = i[2] + chunk_pos.second * 16, bl = i[3];
            Vec3 cur_pos = {{x * 1.0f, y * 1.0f, z * 1.0f}};
            for(int f = 0; f < 6; ++f) if (GETBIT(i[4], f)){
                std::vector<float> cur = DrawingCube::draw_face(app_data, x, y, z, (Block)bl, (Face)f);
                if (highlighted_face == std::make_pair(f, cur_pos)){
                    for(int j = 5; j < 24; j += 6) {
                        cur[j] *= 0.8;
                    }
                }
                for(int i = 0; i < cur.size(); i += 24){
                    for(int t = 0; t < 24; t += 6){
                        for(int j = 0; j < 3; ++j) 
                            vertices.push_back(cur[i + t + j]);
                        for(int j = 3; j < 6; ++j) 
                            color.push_back(cur[i + t + j]);
                        color.push_back(BlockInfo::get_alpha((Block)bl));
                    }

                    int mul = 1;
                    if (f == 5 || f == 0 || f == 2) mul = -1;
                    for(int it = -1; it <= 1; ++it)
                        order.push_back(cnt + 1 + it * mul);
                    for(int it = -1; it <= 1; ++it)
                        order.push_back(cnt + 2 - it * mul);
                    cnt += 4;
                }
            }   
        }
        
        chunk_mesh = Mesh(order, app_data.shader3D, app_data.atlas);
        chunk_mesh.add_vbo(3, vertices);
        chunk_mesh.add_vbo(4, color);
    }

    Mesh get_mesh(App &app_data, Player &player){
        calculate_mesh(app_data, player);
        return chunk_mesh;
    }
};

#endif