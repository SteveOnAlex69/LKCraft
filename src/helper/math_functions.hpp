#ifndef MATH_FUNCTIONS_ONCE
#define MATH_FUNCTIONS_ONCE

#include <cmath>

namespace LKMath{
    const float PI = std::acos(-1);

    float sigmoid(float x){
        return 1.0f / (1.0f + std::exp(-x));
    }

    // remap from [l, r] to [u, v]
    float remap(float x, float l, float r, float u, float v){
        float distance = (x - l) / (r - l);
        return u + (v - u) * distance;
    }
}

#endif