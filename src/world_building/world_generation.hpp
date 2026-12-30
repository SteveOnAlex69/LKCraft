#ifndef WORLD_GENERATION_ONCE
#define WORLD_GENERATION_ONCE

#include "world_gen_algo/world_gen_algo.hpp"

namespace WorldGeneration{
    ChunkMesh* generate_chunk(std::pair<int,int> chunk_pos){
        static WorldGenBase* gen = new PerlinNoise(0);
        return gen -> generate_chunk(chunk_pos);
    }
};

#endif