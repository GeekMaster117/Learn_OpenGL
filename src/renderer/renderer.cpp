#include "renderer/renderer.hpp"

#include <string>
#include <iostream>
#include <stdexcept>

GLenum Renderer::getShaderGLEnum(Renderer::ShaderType type)
{
    switch (type) {
        case Renderer::ShaderType::VERTEX_SHADER:
            return GL_VERTEX_SHADER;
        case Renderer::ShaderType::FRAGMENT_SHADER:
            return GL_FRAGMENT_SHADER;
        default:
            throw std::invalid_argument("Unknown shader type: " + std::to_string(static_cast<int>(type)));
    }
}

GLenum Renderer::getBufferUsageGLEnum(Renderer::BufferUsage usage)
{
    switch (usage) {
        case Renderer::BufferUsage::STATIC_DRAW:
            return GL_STATIC_DRAW;
        case Renderer::BufferUsage::DYNAMIC_DRAW:
            return GL_DYNAMIC_DRAW;
        default:
            throw std::invalid_argument("Unknown buffer usage: " + std::to_string(static_cast<int>(usage)));
    }
}

GLenum Renderer::getAttributeTypeGLEnum(Renderer::AttributeType type)
{
    switch (type) {
        case Renderer::AttributeType::FLOAT:
            return GL_FLOAT;
        case Renderer::AttributeType::INT:
            return GL_INT;
        case Renderer::AttributeType::UNSIGNED_INT:
            return GL_UNSIGNED_INT;
        case Renderer::AttributeType::BYTE:
            return GL_BYTE;
        case Renderer::AttributeType::UNSIGNED_BYTE:
            return GL_UNSIGNED_BYTE;
        default:
            throw std::invalid_argument("Unknown attribute type: " + std::to_string(static_cast<int>(type)));
    }
}

size_t Renderer::getAttributeTypeSize(Renderer::AttributeType type)
{
    switch (type) {
        case Renderer::AttributeType::FLOAT:
            return sizeof(float);
        case Renderer::AttributeType::INT:
            return sizeof(int);
        case Renderer::AttributeType::UNSIGNED_INT:
            return sizeof(unsigned int);
        case Renderer::AttributeType::BYTE:
            return sizeof(char);
        case Renderer::AttributeType::UNSIGNED_BYTE:
            return sizeof(unsigned char);
        default:
            throw std::invalid_argument("Unknown attribute type: " + std::to_string(static_cast<int>(type)));
    }
}

void Renderer::createVAOManager(unsigned int VAO)
{
    this -> vaoManagerMap[VAO] = new VertexArrayAttributeManager();
}

VertexArrayAttributeManager* Renderer::getVAOManager(unsigned int VAO)
{
    auto it = this -> vaoManagerMap.find(VAO);
    if (it != this -> vaoManagerMap.end())
        return it -> second;
    else
        throw std::invalid_argument("VAO Manager not found for VAO: " + std::to_string(VAO));
}

Renderer::Renderer() {}

void Renderer::clearWindow(float r, float g, float b, float a)
{
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT);
}

void Renderer::setViewport(int x, int y, int width, int height)
{
    glViewport(x, y, width, height);
}

unsigned int Renderer::createBufferObject()
{
    unsigned int bufferObject;
    glGenBuffers(1, &bufferObject);
    return bufferObject;
}

unsigned int Renderer::createVertexArrayObject()
{
    unsigned int vao;
    glGenVertexArrays(1, &vao);

    this -> createVAOManager(vao);

    return vao;
}

void Renderer::addVertexArrayAttribute(unsigned int VAO, int index, size_t size, AttributeType type, bool normalised)
{
    VertexArrayAttributeManager::VertexArrayAttribute attribute = {
        index,
        size,
        getAttributeTypeGLEnum(type),
        static_cast<GLboolean>(normalised)
    };

    VertexArrayAttributeManager* manager = this -> getVAOManager(VAO);
    manager -> upsertVertexArrayAttributes(&attribute, 1);
}

void Renderer::bindVertices(unsigned int bufferObject, float* vertices, size_t size, Renderer::BufferUsage usage)
{
    glBindBuffer(GL_ARRAY_BUFFER, bufferObject);
    glBufferData(GL_ARRAY_BUFFER, size, vertices, Renderer::getBufferUsageGLEnum(usage));
}

void Renderer::bindElementIndices(unsigned int bufferObject, unsigned int* indices, size_t size, Renderer::BufferUsage usage)
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, bufferObject);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, indices, Renderer::getBufferUsageGLEnum(usage));
}

void Renderer::bindVertexArrayAttributes(unsigned int VAO)
{
    VertexArrayAttributeManager* manager = this -> getVAOManager(VAO);
    manager -> bindAttributes(VAO);
}

unsigned int Renderer::compileShader(const char* source, Renderer::ShaderType type)
{
    unsigned int shader;
    int glShaderType = Renderer::getShaderGLEnum(type);

    shader = glCreateShader(glShaderType);
    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);

    int success;
    char infoLog[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    return shader;
}

void Renderer::deleteShader(unsigned int shader)
{
    glDeleteShader(shader);
}

unsigned int Renderer::createShaderProgram(unsigned int* shaders, int count)
{
    unsigned int program = glCreateProgram();
    for (int i = 0; i < count; ++i) {
        glAttachShader(program, shaders[i]);
    }
    glLinkProgram(program);

    int success;
    char infoLog[512];
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(program, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }

    return program;
}

void Renderer::useShaderProgram(unsigned int program)
{
    glUseProgram(program);
}

void Renderer::updateShaderVariable(unsigned int program, const char* variableName, float r, float g, float b, float a)
{
    int variableNameLocation = glGetUniformLocation(program, variableName);
    glUniform4f(variableNameLocation, r, g, b, a);
}

void Renderer::drawTriangles(int offset, size_t count)
{
    glDrawArrays(GL_TRIANGLES, offset, static_cast<GLsizei>(count));
}

void Renderer::drawElements(int offset, size_t count, Renderer::AttributeType type)
{
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(count), getAttributeTypeGLEnum(type), reinterpret_cast<void*>(offset * getAttributeTypeSize(type)));
}