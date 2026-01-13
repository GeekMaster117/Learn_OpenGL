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

void Mesh::setBufferData(const void* vertices, const Datatype datatype, const size_t count, const BufferTarget target, const BufferUsage usage)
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
        count * getDatatypeSize(datatype),
        vertices,
        getBufferUsageGLenum(usage)
    );

    if (target == BufferTarget::ARRAY_BUFFER)
        this -> arrayBufferCount = count;
    else
    {
        this -> indicesDatatype = datatype;
        this -> elementArrayBufferCount = count;
    }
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
    State::bindElementArrayBuffer(this -> EBO);
}

Datatype Mesh::getIndicesDatatype() const
{
    return this -> indicesDatatype;
}

size_t Mesh::getArrayBufferCount() const
{
    return this -> arrayBufferCount;
}

size_t Mesh::getElementArrayBufferCount() const
{
    return this -> elementArrayBufferCount;
}