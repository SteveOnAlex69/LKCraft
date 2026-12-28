#include <iostream>
#include <string>
#include <vector>

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include "game_logic/game_logic.hpp"
#include "global/app.hpp"
#include "global/setup/setup.hpp"
#include "mesh/mesh.hpp"

#include <cassert>

int main()
{
    // The program ran successfully!
    std::cout << "Hello World\n";

    App app_data;
    if(SetupGLFW::setup(app_data)) assert(false);
    unsigned shader = SetupShader::setup(app_data);
    if (shader == 0) return -1;
    app_data.defaultShader = shader;

    unsigned atlas = SetupTexture::setup(app_data);
    app_data.atlas = atlas;
    
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);  
    glFrontFace(GL_CCW);
    GameLogic::start_game(app_data);

    clock_t last_frame = clock();

    unsigned accumulated_delta = 0;
    unsigned int frame_cnt = 0;
    while(!glfwWindowShouldClose(app_data.window)){
        glfwPollEvents();    

        clock_t cur_frame = clock();
        unsigned int delta = cur_frame - last_frame;
        last_frame = cur_frame;

        accumulated_delta += delta;
        frame_cnt++;

        GameLogic::each_frame(app_data, delta);

        glfwSwapBuffers(app_data.window);

        if (accumulated_delta >= 1000){
            std::cout << "FPS = " << frame_cnt << std::endl;
            accumulated_delta = 0;
            frame_cnt = 0;
        }
    }

    glfwTerminate();

    // The program closed successfully!
    std::cout << "Goodbye World\n";
    return 0;
}
