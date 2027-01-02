#ifndef WORLD_GEN_ALGO_ONCE
#define WORLD_GEN_ALGO_ONCE

#include "world_gen_base.hpp"


struct Empty: public WorldGenBase{
    Empty(unsigned long long seed): WorldGenBase(seed){}

    ChunkMesh* generate_chunk(std::pair<int,int> chunk_pos) override {
        auto cur = new ChunkMesh(chunk_pos);
        return cur;
    }
};

struct SuperFlat: public WorldGenBase{
    SuperFlat(unsigned long long seed): WorldGenBase(seed){}

    ChunkMesh* generate_chunk(std::pair<int,int> chunk_pos) override {
        auto cur = new ChunkMesh(chunk_pos);

        Block types[] = {BEDROCK, STONE, DIRT, GRASS};
        for(int y = 0; y < 4; ++y){
            Block t = types[y];
            for(int x = 0; x < 16; ++x)
            for(int z = 0; z < 16; ++z)
                cur -> set_block(x, y, z, t);
        }
        return cur;
    }
};

struct StairCase: public WorldGenBase{
    StairCase(unsigned long long seed): WorldGenBase(seed){
    }

    ChunkMesh* generate_chunk(std::pair<int,int> chunk_pos) override {
        auto cur = new ChunkMesh(chunk_pos);

        for(int x = 0; x < 16; ++x)
        for(int z = 0; z < 16; ++z){
            int lim = x + z + 30;
            for(int y = 0; y < lim - 3; ++y)
                cur -> set_block(x, y, z, STONE); 
            for(int y = lim - 3; y < lim - 1; ++y)
                cur -> set_block(x, y, z, DIRT);
            for(int y = lim - 1; y < lim; ++y)
                cur -> set_block(x, y, z, GRASS);
        }
        
        return cur;
    }
};


struct PerlinNoise: public WorldGenBase{
    std::vector<uint64_t> seeds;
    PerlinNoise(uint64_t seed): WorldGenBase(seed){
        seeds.push_back(seed);
        for(int i = 2; i <= 10; ++i) 
            seeds.push_back(Deterministic::splitmix64(seeds.back()));
    }

    ChunkMesh* generate_chunk(std::pair<int,int> chunk_pos) override {
        auto cur = new ChunkMesh(chunk_pos);

        const int LIM_DIRT = 58, LIM_GRASS = 60;
        const int WATER_LEVEL = 60;

        for(int x = 0; x < 16; ++x)
        for(int z = 0; z < 16; ++z){
            int X = x + chunk_pos.first * 16, Z = z + chunk_pos.second * 16;
            int height = 64 + get_terrain(X, Z) * 64;
            cur -> set_block(x, 0, z, BEDROCK);
            for(int y = 1; y < height; ++y){
                Block cur_block = STONE;
                if (y >= std::max(height - 1, LIM_GRASS)) 
                    cur_block = GRASS;
                else if (y >= std::max(height - 3, LIM_DIRT))
                    cur_block = DIRT;
                cur -> set_block(x, y, z, cur_block); 
            }

            for(int y = height; y <= WATER_LEVEL; ++y) {
                cur -> set_block(x, y, z, WATER);
            }
            
        }
        
        return cur;
    }

private:

    float get_terrain(int x, int z){ // spits out a number
        float X1 = (float)x / 50, Z1 = (float)z / 50;
        
        float sum = 0;
        float len = 0;
        for(int it = 0; it <= 3; ++it){
            float p = std::pow(2, it);
            len += 2 / p;
            sum += (N(X1 * p, Z1 * p, seeds[it * 2]) + N(X1 * p + 0.5, Z1 * p + 0.5, seeds[it * 2 + 1])) / p;
        }
        return sum / len;
    }

    // take in a function from [0, 1], and spits out a smooth value from [0, 1]
    static float easing(float x){
        return 6 * std::pow(x, 5) - 15 * std::pow(x, 4) + 10 * std::pow(x, 3);
    }

    // take in a function from [0, 1], and spits out a smooth value from [0, 1]
    static Vec2 get_gradient(int a, int b, uint64_t seed){
        uint64_t x = Deterministic::splitmix64(a + seed), y = Deterministic::splitmix64(b + x + seed);
        uint64_t fi = Deterministic::splitmix64(x + y + seed);
        float angle = Deterministic::randFloat(0, 2 * LKMath::PI, fi);

        return Vec2{{std::sin(angle),
            std::cos(angle)}};
    }

    // take in a function from [0, 1], and spits out a smooth value from [0, 1]

    // I think it spits out a number of -1 to 1
    static float N(float x, float z, uint64_t seed){
        int a = std::floor(x), b = std::floor(z);
        float t1 = x - a, t2 = z - b;
        Vec2 c1 = get_gradient(a, b, seed);
        Vec2 c2 = get_gradient(a + 1, b, seed);
        Vec2 c3 = get_gradient(a, b + 1, seed);
        Vec2 c4 = get_gradient(a + 1, b + 1, seed);

        float v1 = c1.dot(Vec2{{t1, t2}});
        float v2 = c2.dot(Vec2{{t1 - 1, t2}});
        float v3 = c3.dot(Vec2{{t1, t2 - 1}});
        float v4 = c4.dot(Vec2{{t1 - 1, t2 - 1}});

        float v12 = LKMath::lerp(v1, v2, easing(t1)), v34 = LKMath::lerp(v3, v4, easing(t1));
        float v1234 = LKMath::lerp(v12, v34, easing(t2));
        return v1234;
    }
};

#endif