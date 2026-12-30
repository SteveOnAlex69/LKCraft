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

    ChunkMesh(){
        chunk_pos = {0, 0};
        cunk = nullptr;
        dirty = true;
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

    void calculate_mesh(App &app_data){
        if (dirty == false) return;
        dirty = false;
        
        std::vector<float> vertices, color;
        std::vector<unsigned int> order;
        unsigned int cnt = 0;
        std::vector<std::array<unsigned int, 5>> faces = cunk -> get_drawable_faces();
        auto GETBIT = [](int x, int y){return (x >> y) & 1;};
        for(auto i: faces){
            int x = i[0] + chunk_pos.first * 16, y = i[1], z = i[2] + chunk_pos.second * 16, bl = i[3];
            for(int f = 0; f < 6; ++f) if (GETBIT(i[4], f)){
                std::vector<float> cur = DrawingCube::draw_face(app_data, x, y, z, (Block)bl, (Face)f);
                for(int i = 0; i < cur.size(); i += 24){
                    for(int t = 0; t < 24; t += 6){
                        for(int j = 0; j < 3; ++j) 
                            vertices.push_back(cur[i + t + j]);
                        for(int j = 3; j < 6; ++j) 
                            color.push_back(cur[i + t + j]);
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
        
        chunk_mesh = Mesh(order);
        chunk_mesh.add_vbo(3, vertices);
        chunk_mesh.add_vbo(3, color);
    }

    Mesh get_mesh(App &app_data){
        calculate_mesh(app_data);
        return chunk_mesh;
    }
};

#endif