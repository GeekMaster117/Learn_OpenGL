#include "state/state.hpp"

void State::bindArrayBuffer(const GLuint VBO)
{
    if (State::arrayBuffer == VBO)
        return;
    
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    State::arrayBuffer = VBO;
}

void State::bindVertexArray(const GLuint VAO)
{
    if (State::vertexArray == VAO)
        return; 

    glBindVertexArray(VAO);
    State::vertexArray = VAO;
}

void State::bindShaderProgram(const GLuint shaderProgram)
{
    if (State::shaderProgram == shaderProgram)
        return;

    glUseProgram(shaderProgram);
    State::shaderProgram = shaderProgram;
}

void State::bindTexture(const GLuint textureUnit, const GLenum target, const GLuint texture)
{
    if (State::textureUnit != textureUnit)
    {
        glActiveTexture(GL_TEXTURE0 + textureUnit);
        State::textureUnit = textureUnit;
    }

    const std::pair<GLuint, GLenum> unitTargetPair = std::make_pair(textureUnit, target);

    if (State::unitTextureMap[unitTargetPair] != texture)
    {
        glBindTexture(target, texture);
        State::unitTextureMap[unitTargetPair] = texture;
    }
}

void State::reset()
{
    State::arrayBuffer = 0;
    State::vertexArray = 0;
    State::shaderProgram = 0;
    State::textureUnit = 0;
    State::unitTextureMap.clear();
}