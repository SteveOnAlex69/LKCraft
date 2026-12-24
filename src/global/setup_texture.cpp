#define STB_IMAGE_IMPLEMENTATION

#include <stb_image.h>
#include "setup_texture.hpp"
#include <string>

unsigned int loadTexture(const char* path) {
    unsigned int texID = 0;
    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_2D, texID);

    // Crisp pixel-art filtering (no blur)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    stbi_set_flip_vertically_on_load(true); // OpenGL UV (0,0) is bottom-left
    
    int w, h, channels;
    unsigned char* data = stbi_load(path, &w, &h, &channels, 4); // Force RGBA
    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        stbi_image_free(data);
    }
    
    return texID;
}

unsigned int SetupTexture::setup(App& app_data){
    std::string path = std::string(PROJECT_DIR) + "/resource/atlas.png";
    return loadTexture(path.c_str());
}
