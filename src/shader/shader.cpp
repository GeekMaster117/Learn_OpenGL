#include "shader/shader.hpp"

#include "state/state.hpp"

#include <fstream>
#include <sstream>
#include <iostream>

GLenum Shader::getShaderGLEnum(const Shader::ShaderType type)
{
    switch (type) {
        case Shader::ShaderType::VERTEX_SHADER:
            return GL_VERTEX_SHADER;
        case Shader::ShaderType::FRAGMENT_SHADER:
            return GL_FRAGMENT_SHADER;
        default:
            throw std::invalid_argument("Unknown shader type: " + std::to_string(static_cast<int>(type)));
    }
}

Shader::Shader() {}

void Shader::compileShader(const char* source, const Shader::ShaderType type)
{
    unsigned int shaderId;
    int glShaderType = Shader::getShaderGLEnum(type);

    shaderId = glCreateShader(glShaderType);
    glShaderSource(shaderId, 1, &source, NULL);
    glCompileShader(shaderId);

    int success;
    char infoLog[512];
    glGetShaderiv(shaderId, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(shaderId, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    this -> shaderIds.push_back(shaderId);
}

void Shader::deleteAllShaders()
{
    for (unsigned int shaderId : this -> shaderIds)
        glDeleteShader(shaderId);
}

void Shader::link()
{
    unsigned int shaderProgramId = glCreateProgram();
    for (unsigned int shaderId : this -> shaderIds) {
        glAttachShader(shaderProgramId, shaderId);
    }
    glLinkProgram(shaderProgramId);

    int success;
    char infoLog[512];
    glGetProgramiv(shaderProgramId, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgramId, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }

    this -> shaderProgramId = shaderProgramId;
}

void Shader::use()
{
    State::bindShaderProgram(this -> shaderProgramId);
}

void Shader::setBool(const std::string &name, bool value) const
{         
    glUniform1i(glGetUniformLocation(this -> shaderProgramId, name.c_str()), (int)value); 
}

void Shader::setInt(const std::string &name, int value) const
{ 
    glUniform1i(glGetUniformLocation(this -> shaderProgramId, name.c_str()), value); 
}

void Shader::setFloat(const std::string &name, float value) const
{ 
    glUniform1f(glGetUniformLocation(this -> shaderProgramId, name.c_str()), value); 
} 