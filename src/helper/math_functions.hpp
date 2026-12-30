#ifndef MATH_FUNCTIONS_ONCE
#define MATH_FUNCTIONS_ONCE

#include <cmath>
#include <utility>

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

    // relative or absolute error < -1e6

    const float EPS = 1 / 1e6;
    bool equals(float a, float b){
        return abs(a - b) / std::max({abs(a), abs(b), 1.0f}) <= EPS;   
    }

    float lerp(float a, float b, float t){
        return a * (1 - t) + b * t;
    }
}

template<class T1, class T2> 
std::ostream& operator << (std::ostream& os, std::pair<T1, T2> p){
    return os << "(" << p.first << ", " << p.second << ")";
}

#endif