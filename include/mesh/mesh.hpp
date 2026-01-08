#ifndef MESH_HPP
#define MESH_HPP

#include "mesh/mesh_services/vertex_array_attribute_manager.hpp"

class Mesh
{
    private:
        GLuint VBO;
        GLuint VAO;
        float* vertices = nullptr;
        size_t size;

    public:
        Mesh();
        ~Mesh();

        void setVertices(float* vertices, size_t size);
        void removeVertices();
};

#endif