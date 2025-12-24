#include "renderer/backend_services/vertex_array_attribute_manager.hpp"

#include <string>
#include <stdexcept>
#include <unordered_set>

#include "dependencies/opengl_dependencies.hpp"

size_t VertexArrayAttributeManager::sizeofGL(GLenum type) {
    switch (type)
    {
        case GL_FLOAT:
            return sizeof(float);
        case GL_INT:
            return sizeof(int);
        case GL_UNSIGNED_INT:
            return sizeof(unsigned int);
        case GL_SHORT:
            return sizeof(short);
        case GL_UNSIGNED_SHORT:
            return sizeof(unsigned short);
        case GL_BYTE:
            return sizeof(char);
        case GL_UNSIGNED_BYTE:
            return sizeof(unsigned char);
        default:
            throw std::invalid_argument("Unsupported OpenGL Type: " + std::string(std::to_string(type)));
    }
}

VertexArrayAttributeManager::VertexArrayAttributeManager() {}

VertexArrayAttributeManager::VertexArrayAttributeManager(VertexArrayAttribute* attributes, size_t attributesSize)
{
    upsertVertexArrayAttributes(attributes, attributesSize);
}

void VertexArrayAttributeManager::upsertVertexArrayAttributes(VertexArrayAttribute* attributes, size_t attributesSize)
{
    for(size_t idx = 0; idx < attributesSize; ++idx)
    {
        const VertexArrayAttribute& attribute = attributes[idx];

        auto it = this -> indexVectorMap.find(attribute.index);
        if (it != this -> indexVectorMap.end()) 
        {
            size_t vectorIndex = it -> second;

            VertexArrayAttribute& existingAttribute = this -> attributes[vectorIndex];
            this -> stride -= existingAttribute.size * sizeofGL(existingAttribute.type);

            existingAttribute.size = attribute.size;
            existingAttribute.type = attribute.type;
            existingAttribute.normalised = attribute.normalised;
        }
        else
            this -> attributes.push_back(attribute);

        this -> stride += attribute.size * sizeofGL(attribute.type);
    }
}

void VertexArrayAttributeManager::bindAttributes(unsigned int VAO)
{
    glBindVertexArray(VAO);

    size_t currentOffset = 0;
    for (const auto& attribute : attributes)
    {
        glVertexAttribPointer(attribute.index, static_cast<GLint>(attribute.size), attribute.type, attribute.normalised, static_cast<GLsizei>(this -> stride), (void*)currentOffset);
        glEnableVertexAttribArray(attribute.index);

        currentOffset += attribute.size * sizeofGL(attribute.type);
    }
}