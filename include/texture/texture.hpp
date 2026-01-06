#ifndef TEXTURE_HPP
#define TEXTURE_HPP

#define STB_IMAGE_IMPLEMENTATION
#include "image/stb_image.h"

#include "enums/datatype/datatype.hpp"

class Texture
{
    private:
        stbi_uc* imageData = nullptr;
        int imageWidth = 0, imageHeight = 0;

        GLuint textureId;

    public:
        Texture();

        void loadImage(const char* path, const int width, const int height);
        void freeImage();

        void bindImage();

        static void createMipmap();
};

#endif