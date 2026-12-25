#ifndef FOURMATRIX_ONCE
#define FOURMATRIX_ONCE

#include <array>

struct Matrix4{
    std::array<float, 16> a;

    Matrix4(){
        fill(a.begin(), a.end(), 0);
    }

    Matrix4(std::array<float, 16> b){
        a = b;
    }
    

    Matrix4 operator * (Matrix4 other){
        return Matrix4(multiply(a, other.a));
    }

    float* data(){return a.data();}

private:

    std::array<float, 16> multiply(const std::array<float, 16>& A, const std::array<float, 16>& B) {
        std::array<float, 16> res{};
        for (int r = 0; r < 4; ++r) {
            for (int c = 0; c < 4; ++c) {
                float sum = 0.0f;
                for (int k = 0; k < 4; ++k) {
                    sum += A[r * 4 + k] * B[k * 4 + c];
                }
                res[r * 4 + c] = sum;
            }
        }
        return res;
    }
};

#endif