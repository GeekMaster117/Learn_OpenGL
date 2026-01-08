#include "mesh/mesh.hpp"

Mesh::Mesh()
{
    glGenBuffers(1, &(this -> VBO));
    glGenVertexArrays(1, &(this -> VAO));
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