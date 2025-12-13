#ifndef OPENGL_RENDERER_HPP
#define OPENGL_RENDERER_HPP

#include "renderer/renderer.hpp"
#include "renderer/backend_services/vertex_array_attribute_manager.hpp"

#include <stddef.h>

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
VertexArrayAttributeManager* createVertexArrayAttributeManager();
void addVertexArrayAttribute(VertexArrayAttributeManager* manager, int index, size_t size, GLenum type, bool normalised);

void bindVertices(unsigned int bufferObject, float* vertices, size_t size, BufferUsage usage);
void bindVertexArrayAttributes(unsigned int VAO, VertexArrayAttributeManager* manager);

unsigned int compileShader(const char* source, ShaderType type);
void deleteShader(unsigned int shader);

unsigned int createShaderProgram(unsigned int shaders[], int count);
void useShaderProgram(unsigned int program);
void updateShaderVariable(unsigned int program, const char* variableName, float r, float g, float b, float a);

void drawVertices();

#endif