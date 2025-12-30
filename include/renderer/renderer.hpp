#ifndef RENDERER_HPP
#define RENDERER_HPP

#include "renderer/backend_services/vertex_array_attribute_manager.hpp"

#include <unordered_map>

class Renderer
{
    public:
        enum class ShaderType
        {
            VERTEX_SHADER,
            FRAGMENT_SHADER
        };

        enum class BufferUsage
        {
            STATIC_DRAW,
            DYNAMIC_DRAW
        };

        enum class AttributeType
        {
            FLOAT,
            INT,
            UNSIGNED_INT,
            BYTE,
            UNSIGNED_BYTE
        };

    private:
        std::unordered_map<unsigned int, VertexArrayAttributeManager*> vaoManagerMap;

        static GLenum getShaderGLEnum(const ShaderType type);
        static GLenum getBufferUsageGLEnum(const BufferUsage usage);
        static GLenum getAttributeTypeGLEnum(const AttributeType type);
        static size_t getAttributeTypeSize(const AttributeType type);

        void createVAOManager(const unsigned int VAO);
        VertexArrayAttributeManager* getVAOManager(const unsigned int VAO) const;

    public:
        Renderer();

        static void clearWindow(const float r, const float g, const float b, const float a);
        static void setViewport(const int x, const int y, const int width, const int height);

        static unsigned int createBufferObject();

        unsigned int createVertexArrayObject();
        void addVertexArrayAttribute(const unsigned int VAO, const int index, const size_t size, const AttributeType type, const bool normalised);

        static void bindVertices(const unsigned int bufferObject, const float* vertices, const size_t size, const BufferUsage usage);
        static void bindElementIndices(const unsigned int bufferObject, const unsigned int* indices, const size_t size, const BufferUsage usage);
        void bindVertexArrayAttributes(const unsigned int VAO) const;

        static unsigned int compileShader(const char* source, const ShaderType type);
        static void deleteShader(const unsigned int shader);

        static unsigned int createShaderProgram(const unsigned int* shaders, const int count);
        static void useShaderProgram(const unsigned int program);
        static void updateShaderVariable(const unsigned int program, const char* variableName, const float r, const float g, const float b, const float a);

        static void drawTriangles(const int offset, const size_t count);
        static void drawElements(const int offset, const size_t count, const Renderer::AttributeType type);
};

#endif