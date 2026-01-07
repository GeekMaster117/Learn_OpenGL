#include "mesh/mesh.hpp"

Mesh::Mesh()
{
    glGenBuffers(1, &(this -> VBO));
    glGenVertexArrays(1, &(this -> VAO));
}

void Mesh::setVertices(float* vertices, size_t size)
{
    this -> vertices = vertices;
    this -> size = size;
}