#include "setup_3d_shader.hpp"
#include <iostream>

namespace {
    std::string check_compilable(unsigned int shader){
        int success;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success){
            char infoLog[512];
            glGetShaderInfoLog(shader, 512, NULL, infoLog);
            return std::string(infoLog);
        }
        return "";
    }

    unsigned int create_vertex_shader(App &app_data){
        const char *vertexShaderSource = 
            "#version 330 core\n"
            "layout (location = 0) in vec3 aPos;\n"
            "layout (location = 1) in vec4 aUV;\n"
            "uniform mat4 transform;\n"
            "out vec4 vUV;\n"
            "void main()\n"
            "{\n"
            "   vec4 tmp = transform * vec4(aPos, 1.0);\n"
            "   float near = 0.1;\n"
            "   gl_Position = vec4(tmp.x, tmp.y, tmp.z - near, tmp.z);\n"
            "   vUV = aUV;"
            "}\0"
        ;

        unsigned int vertexShader;
        vertexShader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
        glCompileShader(vertexShader);

        std::string infoLog = check_compilable(vertexShader);
        if (infoLog.size()){
            std::cout << "Compiling vertex shader unsuccessful: " << infoLog << std::endl;
            return 0;
        }
        return vertexShader;
    }


    unsigned int create_fragment_shader(App &app_data){
        const char *fragmentShaderSource = 
            "#version 330 core\n"
            "in vec4 vUV;\n"
            "out vec4 FragColor;\n"
            "uniform sampler2D atlas;\n"
            "void main()\n"
            "{\n"
            "   vec2 vUV2 = vec2(vUV.x, vUV.y);\n"
            "   vec4 fc = texture(atlas, vUV2);"
            "   if (fc.a < 0.1)"
            "       discard;"
            "   FragColor = vec4(fc.x * vUV.z, fc.y * vUV.z, fc.z * vUV.z, fc.a * vUV.a);\n"
            "}\0"
        ;
        unsigned int fragmentShader;
        fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
        glCompileShader(fragmentShader);

        std::string infoLog = check_compilable(fragmentShader);
        if (infoLog.size()){
            std::cout << "Compiling fragment shader unsuccessful: " << infoLog << std::endl;
            return 0;
        }
        return fragmentShader;
    }

    unsigned int create_shader_program(App &app_data, unsigned int vertexShader, unsigned int fragmentShader){
        unsigned int shaderProgram = glCreateProgram();
        glAttachShader(shaderProgram, vertexShader);
        glAttachShader(shaderProgram, fragmentShader);
        glLinkProgram(shaderProgram);

        std::string infoLog = check_compilable(shaderProgram);
        if (infoLog.size()){
            std::cout << "Compiling shader unsuccessful: " << infoLog << std::endl;
            return 0;
        }

        return shaderProgram;
    }
}

unsigned int Setup3DShader::setup(App &app_data){
    unsigned int vertexShader = create_vertex_shader(app_data);
    unsigned int fragmentShader = create_fragment_shader(app_data);

    if (vertexShader == 0 || fragmentShader == 0) return 0;

    unsigned int shader = create_shader_program(app_data, vertexShader, fragmentShader);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);  
    if (shader == 0) return 0;
    return shader;
}