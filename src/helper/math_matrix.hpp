#ifndef MATHMATRIX_ONCE
#define MATHMATRIX_ONCE

#include "math_vector.hpp"
#include <array>

template<unsigned int T1, unsigned int T2>
struct Matrix{
    std::array<float, T1 * T2> a;

    Matrix(){
        fill(a.begin(), a.end(), 0);
    }

    Matrix(std::array<float, T1 * T2> b){
        a = b;
    }
    
    template<unsigned int T3>
    Matrix<T1, T3> operator * (Matrix<T2, T3> other){
        return Matrix<T1, T3>(multiply<T1, T2, T3>(a, other.a));
    }

    Vec<T1> operator * (Vec<T2> other){
        return Vec<T1>(multiply<T1, T2, 1>(a, other.a));
    }

    float* data(){return a.data();}

private:

    template<unsigned int T1, unsigned int T2, unsigned int T3>
    static std::array<float, T1 * T3> multiply(const std::array<float, T1 * T2>& A, const std::array<float, T2 * T3>& B) {
        std::array<float, T1 * T3> res{};
        for(int i = 0; i < T1; ++i)
        for(int k = 0; k < T2; ++k)
        for(int j = 0; j < T3; ++j)
            res[i * T3 + j] += A[i * T2 + k] * B[k * T3 + j];
        return res;
    }
};



template<unsigned int T1, unsigned int T2> 
std::ostream& operator << (std::ostream& os, Matrix<T1, T2> a){
    os << "(";
    for(int i = 0; i < T1; ++i){
        os << "(";
        for(int j = 0; j < T2; ++j) {
            os << a.a[i * T2 + j];
            if (j + 1 < T2) os << ", ";
        }
        os << ")";
        if (i + 1 < T1) os << ", ";
    }
    os << ")";
    return os;
}

using Matrix2 = Matrix<2, 2>;
using Matrix3 = Matrix<3, 3>;
using Matrix4 = Matrix<4, 4>;

// rotate counter clockwise
inline Vec2 rotate(Vec2 fi, float angle){
    float s = std::sin(angle), c = std::cos(angle);
    return Matrix2{{
        c, -s,
        s, c
    }} * fi;
}

#endif