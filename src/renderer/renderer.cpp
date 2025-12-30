#include "renderer/renderer.hpp"

#include <string>
#include <iostream>
#include <stdexcept>

GLenum Renderer::getBufferUsageGLEnum(const Renderer::BufferUsage usage)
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

GLenum Renderer::getAttributeTypeGLEnum(const Renderer::AttributeType type)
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

size_t Renderer::getAttributeTypeSize(const Renderer::AttributeType type)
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

void Renderer::createVAOManager(const unsigned int VAO)
{
    this -> vaoManagerMap[VAO] = new VertexArrayAttributeManager();
}

VertexArrayAttributeManager* Renderer::getVAOManager(const unsigned int VAO) const
{
    const auto it = this -> vaoManagerMap.find(VAO);
    if (it != this -> vaoManagerMap.end())
        return it -> second;
    else
        throw std::invalid_argument("VAO Manager not found for VAO: " + std::to_string(VAO));
}

Renderer::Renderer() {}

void Renderer::clearWindow(const float r, const float g, const float b, const float a)
{
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT);
}

void Renderer::setViewport(const int x, const int y, const int width, const int height)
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

void Renderer::addVertexArrayAttribute(const unsigned int VAO, const int index, const size_t size, const AttributeType type, const bool normalised)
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

void Renderer::bindVertices(const unsigned int bufferObject, const float* vertices, const size_t size, const Renderer::BufferUsage usage)
{
    glBindBuffer(GL_ARRAY_BUFFER, bufferObject);
    glBufferData(GL_ARRAY_BUFFER, size, vertices, Renderer::getBufferUsageGLEnum(usage));
}

void Renderer::bindElementIndices(const unsigned int bufferObject, const unsigned int* indices, const size_t size, const Renderer::BufferUsage usage)
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, bufferObject);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, indices, Renderer::getBufferUsageGLEnum(usage));
}

void Renderer::bindVertexArrayAttributes(const unsigned int VAO) const
{
    VertexArrayAttributeManager* manager = this -> getVAOManager(VAO);
    manager -> bindAttributes(VAO);
}

void Renderer::drawTriangles(const int offset, const size_t count)
{
    glDrawArrays(GL_TRIANGLES, offset, static_cast<GLsizei>(count));
}

void Renderer::drawElements(const int offset, const size_t count, const Renderer::AttributeType type)
{
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(count), getAttributeTypeGLEnum(type), reinterpret_cast<void*>(offset * getAttributeTypeSize(type)));
}