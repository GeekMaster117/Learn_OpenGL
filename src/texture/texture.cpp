#include "texture/texture.hpp"

#include <iostream>

Texture::Texture()
{
    glGenTextures(1, &(this -> textureId));
}

void Texture::loadImage(const char* path, const int width, const int height)
{
    int channels;
    this -> imageData = stbi_load(path, &(this -> imageWidth), &(this -> imageHeight), &channels, 0);
}

void Texture::freeImage()
{
    if (this -> imageData == nullptr)
    {
        std::cout << "ERROR::TEXTURE::IMAGE::NOT_LOADED" << std::endl;
        return;
    }
    
    stbi_image_free(this -> imageData);
}

void Texture::bindImage()
{
    if (this -> imageData == nullptr)
    {
        std::cout << "ERROR::TEXTURE::IMAGE::NOT_LOADED" << std::endl;
        return;
    }

    glBindTexture(GL_TEXTURE_2D, this -> textureId);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, this -> imageWidth, this -> imageHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, 0);
}