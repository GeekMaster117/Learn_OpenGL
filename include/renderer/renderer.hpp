#ifndef RENDERER_HPP
#define RENDERER_HPP

#include "renderer/backend_services/vertex_array_attribute_manager.hpp"
#include "enums/datatype/datatype.hpp"

#include <unordered_map>

class Renderer
{
    public:
        enum class BufferUsage
        {
            STATIC_DRAW,
            DYNAMIC_DRAW
        };

    private:
        std::unordered_map<unsigned int, VertexArrayAttributeManager*> vaoManagerMap;

        static GLenum getBufferUsageGLEnum(const BufferUsage usage);

        void createVAOManager(const unsigned int VAO);
        VertexArrayAttributeManager* getVAOManager(const unsigned int VAO) const;

    public:
        Renderer();

        static void clearWindow(const float r, const float g, const float b, const float a);
        static void setViewport(const int x, const int y, const int width, const int height);

        static unsigned int createBufferObject();

        unsigned int createVertexArrayObject();
        void addVertexArrayAttribute(const unsigned int VAO, const int index, const size_t size, const Datatype type, const bool normalised);

        static void bindVertices(const unsigned int bufferObject, const float* vertices, const size_t size, const BufferUsage usage);
        static void bindElementIndices(const unsigned int bufferObject, const unsigned int* indices, const size_t size, const BufferUsage usage);
        void bindVertexArrayAttributes(const unsigned int VAO) const;

        static void drawTriangles(const int offset, const size_t count);
        static void drawElements(const int offset, const size_t count, const Datatype type);
};

#endif