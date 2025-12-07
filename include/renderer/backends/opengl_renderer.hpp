#ifndef OPENGL_RENDERER_HPP
#define OPENGL_RENDERER_HPP

#include "renderer/renderer.hpp"

#include <cstddef>

enum class ShaderType {
VERTEX_SHADER,
FRAGMENT_SHADER
};

enum class BufferUsage {
    STATIC_DRAW,
    DYNAMIC_DRAW
};

int getShaderGLEnum(ShaderType type);
int getBufferUsageGLEnum(BufferUsage usage);

unsigned int createBufferObject();
unsigned int createVertexArrayObject();

void bindVertices(unsigned int bufferObject, float* vertices, size_t size, BufferUsage usage);
void bindVertexAttributes(unsigned int bufferObject, int index, int size, int type, int stride);

unsigned int compileShader(const char* source, ShaderType type);
void deleteShader(unsigned int shader);

unsigned int createShaderProgram(unsigned int shaders[], int count);
void useShaderProgram(unsigned int program);
void updateShaderVariable(unsigned int program, const char* variableName, float r, float g, float b, float a);

void drawVertices();

#endif