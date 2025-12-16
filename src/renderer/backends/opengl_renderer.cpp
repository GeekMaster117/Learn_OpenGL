#include "renderer/renderer.hpp"
#include "renderer/backends/opengl_renderer.hpp"
#include "renderer/backend_services/vertex_array_attribute_manager.hpp"

#include <glad/glad.h>

#include <stdexcept>

void clearWindow(float r, float g, float b, float a) {
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT);
}

void setViewport(int x, int y, int width, int height) {
    glViewport(x, y, width, height);
}

int OpenGLRenderer::getShaderGLEnum(OpenGLRenderer::ShaderType type) {
    switch (type) {
        case OpenGLRenderer::ShaderType::VERTEX_SHADER:
            return GL_VERTEX_SHADER;
        case OpenGLRenderer::ShaderType::FRAGMENT_SHADER:
            return GL_FRAGMENT_SHADER;
        default:
            throw std::invalid_argument("Unknown shader type: " + static_cast<int>(type));
    }
}

int OpenGLRenderer::getBufferUsageGLEnum(OpenGLRenderer::BufferUsage usage) {
    switch (usage) {
        case OpenGLRenderer::BufferUsage::STATIC_DRAW:
            return GL_STATIC_DRAW;
        case OpenGLRenderer::BufferUsage::DYNAMIC_DRAW:
            return GL_DYNAMIC_DRAW;
        default:
            throw std::invalid_argument("Unknown buffer usage: " + static_cast<int>(usage));
    }
}

unsigned int OpenGLRenderer::createBufferObject() {
    unsigned int bufferObject;
    glGenBuffers(1, &bufferObject);
    return bufferObject;
}

unsigned int OpenGLRenderer::createVertexArrayObject() {
    unsigned int vao;
    glGenVertexArrays(1, &vao);

    this -> vaoManagerMap[vao] = new VertexArrayAttributeManager();

    return vao;
}

void OpenGLRenderer::addVertexArrayAttribute(unsigned int VAO, int index, size_t size, GLenum type, bool normalised) {
    VertexArrayAttributeManager::VertexArrayAttribute attribute = {
        index,
        size,
        type,
        static_cast<GLboolean>(normalised)
    };

    auto it = this -> vaoManagerMap.find(VAO);
    if (it == this -> vaoManagerMap.end())
        throw std::invalid_argument("VAO not found: " + VAO);

    VertexArrayAttributeManager* manager = it -> second;
    manager -> upsertVertexArrayAttributes(&attribute, 1);
}

void OpenGLRenderer::bindVertices(unsigned int bufferObject, float* vertices, size_t size, OpenGLRenderer::BufferUsage usage) {
    glBindBuffer(GL_ARRAY_BUFFER, bufferObject);
    glBufferData(GL_ARRAY_BUFFER, size, vertices, OpenGLRenderer::getBufferUsageGLEnum(usage));
}

void OpenGLRenderer::bindVertexArrayAttributes(unsigned int VAO) {
    auto it = this -> vaoManagerMap.find(VAO);
    if (it == this -> vaoManagerMap.end())
        throw std::invalid_argument("VAO not found: " + VAO);

    VertexArrayAttributeManager* manager = it -> second;
    manager -> bindAttributes(VAO);
}

unsigned int OpenGLRenderer::compileShader(const char* source, OpenGLRenderer::ShaderType type) {
    unsigned int shader;
    int glShaderType = OpenGLRenderer::getShaderGLEnum(type);

    shader = glCreateShader(glShaderType);
    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);
    return shader;
}

void OpenGLRenderer::deleteShader(unsigned int shader) {
    glDeleteShader(shader);
}

unsigned int OpenGLRenderer::createShaderProgram(unsigned int* shaders, int count) {
    unsigned int program = glCreateProgram();
    for (int i = 0; i < count; i++) {
        glAttachShader(program, shaders[i]);
    }
    glLinkProgram(program);
    return program;
}

void OpenGLRenderer::useShaderProgram(unsigned int program) {
    glUseProgram(program);
}

void OpenGLRenderer::updateShaderVariable(unsigned int program, const char* variableName, float r, float g, float b, float a)
{
    int variableNameLocation = glGetUniformLocation(program, variableName);
    glUniform4f(variableNameLocation, r, g, b, a);
}

void OpenGLRenderer::drawVertices() {
    glDrawArrays(GL_TRIANGLES, 0, 3);
}