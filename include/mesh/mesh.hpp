#ifndef MESH_HPP
#define MESH_HPP

#include "mesh/mesh_services/vertex_array_attribute_manager.hpp"
#include "enums/buffer/buffer.hpp"

class Mesh
{
    private:
        GLuint VBO;
        GLuint VAO;
        GLuint EBO;

        VertexArrayAttributeManager vaoManager;

    public:
        Mesh();

        void destroy();

        void setBufferData(const void* vertices, const size_t count, BufferTarget target, BufferUsage usage);

        void addVertexArrayAttribute(const int index, const size_t size, const Datatype type, const bool normalised);
        void setupVertexArrayAttributes();

        void bindMesh() const;
};

#endif