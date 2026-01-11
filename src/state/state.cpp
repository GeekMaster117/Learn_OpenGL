#include "state/state.hpp"

GLuint State::arrayBuffer = 0;
GLuint State::elementArrayBuffer = 0;
GLuint State::vertexArray = 0;
GLuint State::shaderProgram = 0;
GLuint State::textureUnit = 0;
std::unordered_map<unsigned int, GLuint> State::unitTextureMap = std::unordered_map<unsigned int, GLuint>();

unsigned int State::makeUnitTextureMapKey(GLuint textureUnit, GLenum target)
{
    return (static_cast<unsigned int>(textureUnit) << 16) | static_cast<unsigned int>(target);
}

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

void State::bindElementArrayBuffer(const GLuint EBO)
{
    if (State::elementArrayBuffer == EBO)
        return;
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    State::elementArrayBuffer = EBO;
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

    const unsigned int unitTargetKey = State::makeUnitTextureMapKey(textureUnit, target);

    auto it = State::unitTextureMap.find(unitTargetKey);
    if (it == State::unitTextureMap.end() || it -> second != texture)
    {
        glBindTexture(target, texture);
        State::unitTextureMap[unitTargetKey] = texture;
    }
}

void State::reset()
{
    State::arrayBuffer = 0;
    State::elementArrayBuffer = 0;
    State::vertexArray = 0;
    State::shaderProgram = 0;
    State::textureUnit = 0;
    State::unitTextureMap.clear();
}