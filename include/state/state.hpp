#ifndef STATE_HPP
#define STATE_HPP

#ifdef EMSCRIPTEN
    #include "dependencies/webgl_dependencies.hpp"
#else
    #include "dependencies/opengl_dependencies.hpp"
#endif

#include <unordered_map>

class State
{
    private:
        static GLuint arrayBuffer;
        static GLuint elementArrayBuffer;
        static GLuint vertexArray;
        static GLuint shaderProgram;
        static GLuint textureUnit;
        static std::unordered_map<unsigned int, GLuint> unitTextureMap;

        static unsigned int makeUnitTextureMapKey(GLuint textureUnit, GLenum target);
    
    public:
        static void bindArrayBuffer(const GLuint VBO);
        static void bindVertexArray(const GLuint VAO);
        static void bindElementArrayBuffer(const GLuint EBO);
        static void bindShaderProgram(const GLuint shaderProgram);
        static void bindTexture(const GLuint textureUnit, const GLenum target, const GLuint texture);

        static void reset();
};

#endif