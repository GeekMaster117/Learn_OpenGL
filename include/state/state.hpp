#ifndef STATE_HPP
#define STATE_HPP

#ifdef EMSCRIPTEN
    #include "dependencies/webgl_dependencies.hpp"
#else
    #include "dependencies/opengl_dependencies.hpp"
#endif

#include <unordered_map>
#include <utility>

class State
{
    private:
        static GLuint arrayBuffer;
        static GLuint vertexArray;
        static GLuint shaderProgram;
        static GLuint textureUnit;
        static std::unordered_map<std::pair<GLuint, GLenum>, GLuint> unitTextureMap;
    
    public:
        static void bindArrayBuffer(const GLuint VBO);
        static void bindVertexArray(const GLuint VAO);
        static void bindShaderProgram(const GLuint shaderProgram);
        static void bindTexture(const GLuint textureUnit, const GLenum target, const GLuint texture);

        static void reset();
};

#endif