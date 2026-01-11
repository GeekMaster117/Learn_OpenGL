#include "mesh/mesh_services/vertex_array_attribute_manager.hpp"

#include "state/state.hpp"

#include <string>
#include <stdexcept>
#include <unordered_set>

VertexArrayAttributeManager::VertexArrayAttributeManager() {}

VertexArrayAttributeManager::VertexArrayAttributeManager(const VertexArrayAttributeManager::VertexArrayAttribute* attributes, const size_t attributesSize)
{
    upsertVertexArrayAttributes(attributes, attributesSize);
}

void VertexArrayAttributeManager::upsertVertexArrayAttributes(const VertexArrayAttributeManager::VertexArrayAttribute* attributes, const size_t attributesSize)
{
    for(size_t idx = 0; idx < attributesSize; ++idx)
    {
        const VertexArrayAttribute& attribute = attributes[idx];

        const auto it = this -> indexVectorMap.find(attribute.index);
        if (it != this -> indexVectorMap.end()) 
        {
            const size_t vectorIndex = it -> second;

            VertexArrayAttribute& existingAttribute = this -> attributes[vectorIndex];
            this -> stride -= existingAttribute.size * getDatatypeSize(existingAttribute.type);

            existingAttribute.size = attribute.size;
            existingAttribute.type = attribute.type;
            existingAttribute.normalised = attribute.normalised;
        }
        else
            this -> attributes.push_back(attribute);

        this -> stride += attribute.size * getDatatypeSize(attribute.type);
    }
}

void VertexArrayAttributeManager::setupVertexArrayAttributes(const unsigned int VAO)
{
    State::bindVertexArray(VAO);

    size_t currentOffset = 0;
    for (const auto& attribute : this -> attributes)
    {
        glVertexAttribPointer(attribute.index, static_cast<GLint>(attribute.size), getDatatypeGLenum(attribute.type), static_cast<GLboolean>(attribute.normalised), static_cast<GLsizei>(this -> stride), (void*)currentOffset);
        glEnableVertexAttribArray(attribute.index);

        currentOffset += attribute.size * getDatatypeSize(attribute.type);
    }
}