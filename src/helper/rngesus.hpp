#ifndef RNGESUS_HPP
#define RNGESUS_HPP

#include <random>

using ll = long long;

namespace Rngesus {
    inline std::mt19937_64 rng(1);

    // Inclusive [l, r]
    inline ll randInt(ll l, ll r) {
        return std::uniform_int_distribution<ll>(l, r)(rng);
    }

    inline float randFloat(float l, float r) {
        return std::uniform_real_distribution<float>(l, r)(rng);
    }
}

#endif