#include "mesh/mesh.hpp"

#include "enums/datatype/datatype.hpp"

Mesh::Mesh()
{
    glGenBuffers(1, &(this -> VBO));
    glGenVertexArrays(1, &(this -> VAO));

    this -> vaoManager = VertexArrayAttributeManager();
}

Mesh::~Mesh()
{
    glDeleteBuffers(1, &(this -> VBO));
    glDeleteVertexArrays(1, &(this -> VAO));
}

void Mesh::setVertices(float* vertices, size_t size)
{
    this -> vertices = vertices;
    this -> size = size;
}

void Mesh::removeVertices()
{
    this -> vertices == nullptr;
    this -> size = 0;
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

void Mesh::bindMesh() const
{
    glBindBuffer(GL_ARRAY_BUFFER, this -> VBO);
    glBufferData(GL_ARRAY_BUFFER, this -> size * sizeof(float), this -> vertices, GL_STATIC_DRAW);

    glBindVertexArray(this -> VAO);

    this -> vaoManager.bindAttributes(this -> VAO);
}