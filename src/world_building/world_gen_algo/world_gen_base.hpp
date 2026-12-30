#ifndef WORLD_GEN_BASE_ONCE
#define WORLD_GEN_BASE_ONCE

#include "../chunk_mesh.hpp"

struct WorldGenBase{
    unsigned long long seed;
    WorldGenBase(unsigned long long _seed): seed(_seed){}

    virtual ChunkMesh* generate_chunk(std::pair<int,int> chunk) = 0;    
    virtual ~WorldGenBase() = default; 

};

#endif