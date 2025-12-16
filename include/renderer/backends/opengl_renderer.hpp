#ifndef OPENGL_RENDERER_HPP
#define OPENGL_RENDERER_HPP

#include "renderer/renderer.hpp"
#include "renderer/backend_services/vertex_array_attribute_manager.hpp"

#include <stddef.h>
#include <unordered_map>

class OpenGLRenderer
{
    public:
        enum class ShaderType {
            VERTEX_SHADER,
            FRAGMENT_SHADER
        };

        enum class BufferUsage {
            STATIC_DRAW,
            DYNAMIC_DRAW
        };

    private:
        static int getShaderGLEnum(ShaderType type);
        static int getBufferUsageGLEnum(BufferUsage usage);

        std::unordered_map<unsigned int, VertexArrayAttributeManager*> vaoManagerMap;

    public:
        static unsigned int createBufferObject();

        unsigned int createVertexArrayObject();
        void addVertexArrayAttribute(unsigned int VAO, int index, size_t size, GLenum type, bool normalised);

        static void bindVertices(unsigned int bufferObject, float* vertices, size_t size, BufferUsage usage);
        void bindVertexArrayAttributes(unsigned int VAO);

        static unsigned int compileShader(const char* source, ShaderType type);
        static void deleteShader(unsigned int shader);

        static unsigned int createShaderProgram(unsigned int* shaders, int count);
        static void useShaderProgram(unsigned int program);
        static void updateShaderVariable(unsigned int program, const char* variableName, float r, float g, float b, float a);

        static void drawVertices();
};

#endif