#ifndef MATHVECTOR_ONCE
#define MATHVECTOR_ONCE

#include <array>
#include <cmath>
#include "math_functions.hpp"

template<unsigned int T>
struct Vec{
    std::array<float, T> a;

    Vec(){
        fill(a.begin(), a.end(), 0);
    }

    Vec(std::array<float, T> b){
        a = b;
    }

    Vec<T>& operator += (Vec<T> other){
        for(int it = 0; it < T; ++it)
            a[it] += other.a[it];
        return *this;
    }
    Vec<T> operator + (Vec<T> other) const {
        Vec<T> tmp = *this;
        return tmp += other;
    }
    Vec<T>& operator -= (Vec<T> other){
        for(int it = 0; it < T; ++it)
            a[it] -= other.a[it];
        return *this;
    }
    Vec<T> operator - (Vec<T> other) const {
        Vec<T> tmp = *this;
        return tmp -= other;
    }
    Vec<T>& operator *= (float other){
        for(int it = 0; it < T; ++it) 
            a[it] *= other;
        return *this;
    }
    Vec<T> operator * (float other) const {
        Vec<T> tmp = *this;
        return tmp *= other;
    }
    Vec<T>& operator /= (float other){
        for(int it = 0; it < T; ++it) 
            a[it] /= other;
        return *this;
    }
    Vec<T> operator / (float other) const {
        Vec<T> tmp = *this;
        return tmp /= other;
    }

    float dist2() const {
        float ans = 0;
        for(int it = 0; it < T; ++it)
            ans += a[it] * a[it];
        return ans;
    }
    float dist() const {return std::sqrt(dist2());}

    Vec<T> normalize() const {
        return (*this) / dist();
    }

    float dot(Vec<T> other) const {
        float ans = 0;
        for(int it = 0; it < T; ++it)
            ans += a[it] * other.a[it];
        return ans;
    }

    float* data(){return a.data();}

    float& x() requires (T >= 1) {return a[0];}
    float& y() requires (T >= 2) {return a[1];}
    float& z() requires (T >= 3) {return a[2];}
    float& w() requires (T >= 4) {return a[3];}

    bool operator == (const Vec<T> &other) const{
        for(int i = 0; i < T; ++i) 
        if (!LKMath::equals(a[i], other.a[i]))
            return false;
        return true;
    }
};


template<unsigned int T> 
std::ostream& operator << (std::ostream& os, Vec<T> a){
    os << "(";
    for(int i = 0; i + 1 < T; ++i) os << a.a[i] << ", ";
    os << a.a[T - 1] << ")";
    return os;
}

using Vec2 = Vec<2>;
using Vec3 = Vec<3>;
using Vec4 = Vec<4>;

#endif