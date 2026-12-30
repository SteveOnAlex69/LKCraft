#ifndef APP_ONCE
#define APP_ONCE

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <utility>

#include <iostream>

struct App{
    const unsigned int WIDTH = 1200;
    const unsigned int HEIGHT = 800;
    GLFWwindow* window;
    unsigned int shader3D, shader2D;

    const unsigned int ATLAS_HEIGHT = 8;
    const unsigned int ATLAS_WIDTH = 8;
    const unsigned int TEXTURE_SIZE = 16;
    unsigned int atlas, gui_atlas;

    App(){
        window = nullptr;
        shader3D = shader2D = 0;
        atlas = gui_atlas = 0;
    }

    // just assume everyone get the same atlas
    std::pair<float, float> get_UV(int texture, int corner){
        int dx = texture % ATLAS_WIDTH;
        int dy = texture / ATLAS_WIDTH;
        
        dx *= TEXTURE_SIZE; dy *= TEXTURE_SIZE;
        if (corner % 2 == 1) dx += TEXTURE_SIZE;
        if (corner % 4 >= 2) dy += TEXTURE_SIZE;

        float ansx = (float) dx / TEXTURE_SIZE / ATLAS_WIDTH;
        float ansy = (float) dy / TEXTURE_SIZE / ATLAS_HEIGHT;

        return std::make_pair(ansx, ansy);
    }
};

#endif