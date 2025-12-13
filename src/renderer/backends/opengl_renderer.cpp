#include "renderer/renderer.hpp"
#include "renderer/backends/opengl_renderer.hpp"
#include "renderer/backend_services/vertex_array_attribute_manager.hpp"

#include <glad/glad.h>

#include <stdexcept>

int getShaderGLEnum(ShaderType type) {
    switch (type) {
        case ShaderType::VERTEX_SHADER:
            return GL_VERTEX_SHADER;
        case ShaderType::FRAGMENT_SHADER:
            return GL_FRAGMENT_SHADER;
        default:
            throw new std::invalid_argument("Unknown shader type");
    }
}

int getBufferUsageGLEnum(BufferUsage usage) {
    switch (usage) {
        case BufferUsage::STATIC_DRAW:
            return GL_STATIC_DRAW;
        case BufferUsage::DYNAMIC_DRAW:
            return GL_DYNAMIC_DRAW;
        default:
            throw new std::invalid_argument("Unknown buffer usage");
    }
}

void clearWindow(float r, float g, float b, float a) {
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT);
}

void setViewport(int x, int y, int width, int height) {
    glViewport(x, y, width, height);
}

unsigned int createBufferObject() {
    unsigned int bufferObject;
    glGenBuffers(1, &bufferObject);
    return bufferObject;
}

unsigned int createVertexArrayObject() {
    unsigned int vao;
    glGenVertexArrays(1, &vao);
    return vao;
}

VertexArrayAttributeManager* createVertexArrayAttributeManager() {
    return new VertexArrayAttributeManager();
}

void addVertexArrayAttribute(VertexArrayAttributeManager* manager, int index, size_t size, GLenum type, bool normalised) {
    VertexArrayAttributeManager::VertexArrayAttribute attribute = {
        index,
        size,
        type,
        static_cast<GLboolean>(normalised)
    };

    manager -> upsertVertexArrayAttributes(&attribute, 1);
}

void bindVertices(unsigned int bufferObject, float* vertices, size_t size, BufferUsage usage) {
    glBindBuffer(GL_ARRAY_BUFFER, bufferObject);
    glBufferData(GL_ARRAY_BUFFER, size, vertices, getBufferUsageGLEnum(usage));
}

void bindVertexArrayAttributes(unsigned int VAO, VertexArrayAttributeManager* manager) {
    manager -> bindAttributes(VAO);
}

unsigned int compileShader(const char* source, ShaderType type) {
    unsigned int shader;
    int glShaderType = getShaderGLEnum(type);

    shader = glCreateShader(glShaderType);
    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);
    return shader;
}

void deleteShader(unsigned int shader) {
    glDeleteShader(shader);
}

unsigned int createShaderProgram(unsigned int* shaders, int count) {
    unsigned int program = glCreateProgram();
    for (int i = 0; i < count; i++) {
        glAttachShader(program, shaders[i]);
    }
    glLinkProgram(program);
    return program;
}

void useShaderProgram(unsigned int program) {
    glUseProgram(program);
}

void updateShaderVariable(unsigned int program, const char* variableName, float r, float g, float b, float a)
{
    int variableNameLocation = glGetUniformLocation(program, variableName);
    glUniform4f(variableNameLocation, r, g, b, a);
}

void drawVertices() {
    glDrawArrays(GL_TRIANGLES, 0, 3);
}