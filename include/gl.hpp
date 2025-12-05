#ifndef GL_HPP
#define GL_HPP

#include <cstddef>

enum class ShaderType {
    VERTEX_SHADER,
    FRAGMENT_SHADER
};

void clearWindow(float r, float g, float b, float a);

void setViewport(int x, int y, int width, int height);

unsigned int bindVertices(float* vertices, size_t size);

unsigned int bindVertexAttributes(int index, int size, int type, int stride);

unsigned int compileShader(const char* source, ShaderType type);

void deleteShader(unsigned int shader);

unsigned int createShaderProgram(unsigned int shaders[], int count);

void useShaderProgram(unsigned int program);

void drawVertices();

#endif