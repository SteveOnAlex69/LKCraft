#ifndef THREEVECTOR_ONCE
#define THREEVECTOR_ONCE

#include <array>
#include <cmath>

struct Vec3{
    std::array<float, 3> a;

    Vec3(){
        fill(a.begin(), a.end(), 0);
    }

    Vec3(std::array<float, 3> b){
        a = b;
    }

    Vec3& operator += (Vec3 other){
        for(int it = 0; it < 3; ++it)
            a[it] += other.a[it];
        return *this;
    }
    Vec3 operator + (Vec3 other) const {
        Vec3 tmp = *this;
        return tmp += other;
    }
    Vec3& operator -= (Vec3 other){
        for(int it = 0; it < 3; ++it)
            a[it] -= other.a[it];
        return *this;
    }
    Vec3 operator - (Vec3 other) const {
        Vec3 tmp = *this;
        return tmp -= other;
    }
    Vec3& operator *= (float other){
        for(int it = 0; it < 3; ++it) 
            a[it] *= other;
        return *this;
    }
    Vec3 operator * (float other) const {
        Vec3 tmp = *this;
        return tmp *= other;
    }
    Vec3& operator /= (float other){
        for(int it = 0; it < 3; ++it) 
            a[it] /= other;
        return *this;
    }
    Vec3 operator / (float other) const {
        Vec3 tmp = *this;
        return tmp /= other;
    }

    float dist2() const {
        float ans = 0;
        for(int it = 0; it < 3; ++it)
            ans += a[it] * a[it];
        return ans;
    }
    float dist() const {return std::sqrt(dist2());}

    Vec3 normalize() const {
        return (*this) / dist();
    }

    float dot(Vec3 other) const {
        float ans = 0;
        for(int it = 0; it < 3; ++it)
            ans += a[it] * other.a[it];
        return ans;
    }

    float* data(){return a.data();}
};

#endif