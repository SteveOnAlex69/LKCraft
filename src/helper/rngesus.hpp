#ifndef RNGESUS_HPP
#define RNGESUS_HPP

#include <random>
#include "math_functions.hpp"

using ll = long long;

namespace Rngesus {
    inline std::mt19937_64 rng(1);

    ll randInt(ll l, ll r) {
        return std::uniform_int_distribution<ll>(l, r)(rng);
    }

    float randFloat(float l, float r) {
        return std::uniform_real_distribution<float>(l, r)(rng);
    }
}

namespace Deterministic{
    uint64_t splitmix64(uint64_t x) {
        // http://unimi.it
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }

    // random float from [0, 1]
    float randFloat(uint64_t x){
        const uint64_t DCM = 0 - 1;
        return (float)splitmix64(x) / DCM;
    }

    float randFloat(float l, float r, uint64_t x){
        return LKMath::lerp(l, r, randFloat(x));
    }
}


#endif