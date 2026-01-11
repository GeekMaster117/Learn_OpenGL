#include "mesh/mesh.hpp"

#include "enums/datatype/datatype.hpp"
#include "state/state.hpp"

#include <string>
#include <stdexcept>

Mesh::Mesh()
{
    glGenBuffers(1, &(this -> VBO));
    glGenBuffers(1, &(this -> EBO));
    glGenVertexArrays(1, &(this -> VAO));
}

void Mesh::destroy()
{
    glDeleteBuffers(1, &(this -> VBO));
    glDeleteBuffers(1, &(this -> EBO));
    glDeleteVertexArrays(1, &(this -> VAO));
}

void Mesh::setBufferData(const void* vertices, const size_t count, BufferTarget target, BufferUsage usage)
{
    State::bindVertexArray(this -> VAO);
    
    if (target == BufferTarget::ARRAY_BUFFER)
        State::bindArrayBuffer(this -> VBO);
    else if (target == BufferTarget::ELEMENT_ARRAY_BUFFER)
        State::bindElementArrayBuffer(this -> EBO);
    else
        throw std::invalid_argument("Unknown Buffer Target: " + std::to_string(static_cast<int>(target)));;

    glBufferData(
        getBufferTargetGLenum(target),
        count * sizeof(float),
        vertices,
        getBufferUsageGLenum(usage)
    );
}

void Mesh::addVertexArrayAttribute(const int index, const size_t size, const Datatype type, const bool normalised)
{
    VertexArrayAttributeManager::VertexArrayAttribute attribute = {
        index,
        size,
        type,
        normalised
    };

    this -> vaoManager.upsertVertexArrayAttributes(&attribute, 1);
}

void Mesh::setupVertexArrayAttributes()
{
    this -> vaoManager.setupVertexArrayAttributes(this -> VAO);
}

void Mesh::bindMesh() const
{
    State::bindVertexArray(this -> VAO);
    State::bindArrayBuffer(this -> VBO);
}