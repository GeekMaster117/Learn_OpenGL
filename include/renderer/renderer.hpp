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

        static GLenum getShaderGLEnum(ShaderType type);
        static GLenum getBufferUsageGLEnum(BufferUsage usage);
        static GLenum getAttributeTypeGLEnum(AttributeType type);
        static size_t getAttributeTypeSize(AttributeType type);

        void createVAOManager(unsigned int VAO);
        VertexArrayAttributeManager* getVAOManager(unsigned int VAO);

    public:
        Renderer();

        static void clearWindow(float r, float g, float b, float a);
        static void setViewport(int x, int y, int width, int height);

        static unsigned int createBufferObject();

        unsigned int createVertexArrayObject();
        void addVertexArrayAttribute(unsigned int VAO, int index, size_t size, AttributeType type, bool normalised);

        static void bindVertices(unsigned int bufferObject, float* vertices, size_t size, BufferUsage usage);
        static void bindElementIndices(unsigned int bufferObject, unsigned int* indices, size_t size, BufferUsage usage);
        void bindVertexArrayAttributes(unsigned int VAO);

        static unsigned int compileShader(const char* source, ShaderType type);
        static void deleteShader(unsigned int shader);

        static unsigned int createShaderProgram(unsigned int* shaders, int count);
        static void useShaderProgram(unsigned int program);
        static void updateShaderVariable(unsigned int program, const char* variableName, float r, float g, float b, float a);

        static void drawTriangles(int offset, size_t count);
        static void drawElements(int offset, size_t count, Renderer::AttributeType type);
};

#endif