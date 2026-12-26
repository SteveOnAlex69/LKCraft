#ifndef FAKEMAP_HPP
#define FAKEMAP_HPP

#include <vector>
#include <memory> 

// this is map, but only for 4 x 4 range
// because map queries in O(log), making it unoptimal for querying

template<class T> 
struct FakeMap{ 
    static const int BLOCK = 16;
    T* a[BLOCK][BLOCK];
    
    FakeMap(){
        for(int i = 0; i < BLOCK; ++i)
        for(int j = 0; j < BLOCK; ++j) {
            a[i][j] = nullptr;
        }
    }

    ~FakeMap(){
        for(int i = 0; i < BLOCK; ++i)
        for(int j = 0; j < BLOCK; ++j) if (a[i][j])
            delete a[i][j];
    }

    void set(int i, int j, T* b){
        a[i][j] = b;
    }

    T* get(int i, int j){
        return a[i][j];
    }
};

#endif