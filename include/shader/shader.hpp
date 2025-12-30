#ifndef SHADER_HPP
#define SHADER_HPP

#ifdef EMSCRIPTEN
    #include "dependencies/webgl_dependencies.hpp"
#else
    #include "dependencies/opengl_dependencies.hpp"
#endif
  
#include <string>
#include <vector>

class Shader
{
    public:
        enum class ShaderType
        {
            VERTEX_SHADER,
            FRAGMENT_SHADER
        };

    private:
        unsigned int shaderProgramId;

        std::vector<unsigned int> shaderIds;

        static GLenum getShaderGLEnum(const ShaderType type);

    public:
        Shader();

        void compileShader(const char* source, const ShaderType type);
        void deleteAllShaders();

        void link();
        void use();

        void setBool(const std::string &name, bool value) const;  
        void setInt(const std::string &name, int value) const;   
        void setFloat(const std::string &name, float value) const;
};
  
#endif