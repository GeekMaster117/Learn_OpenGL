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

        Datatype indicesDatatype = Datatype::None;
        size_t arrayBufferCount = 0;
        size_t elementArrayBufferCount = 0;

    public:
        Mesh();

        void destroy();

        void setBufferData(const void* vertices, const Datatype datatype, const size_t count, const BufferTarget target, const BufferUsage usage);

        void addVertexArrayAttribute(const int index, const size_t size, const Datatype type, const bool normalised);
        void setupVertexArrayAttributes();

        void bindMesh() const;

        Datatype getIndicesDatatype() const;
        size_t getArrayBufferCount() const;
        size_t getElementArrayBufferCount() const;
};

#endif