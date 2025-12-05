#include "gl.hpp"

#include <glad/glad.h>

#include <stdexcept>

void clearWindow(float r, float g, float b, float a) {
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT);
}

void setViewport(int x, int y, int width, int height) {
    glViewport(x, y, width, height);
}

unsigned int bindVertices(float* vertices, size_t size) {
    unsigned int VBO;
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);
    return VBO;
}

unsigned int bindVertexAttributes(int index, int size, int type, int stride) {
    unsigned int VAO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
    glVertexAttribPointer(index, size, type, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(index);
    return VAO;
}

int getShaderGLEnum(ShaderType type) {
    switch (type) {
        case ShaderType::VERTEX_SHADER:
            return GL_VERTEX_SHADER;
        case ShaderType::FRAGMENT_SHADER:
            return GL_FRAGMENT_SHADER;
        default:
            throw new std::invalid_argument("Unknown shader type");
    }
}

unsigned int compileShader(const char* source, ShaderType type) {
    unsigned int shader;
    int glShaderType = getShaderGLEnum(type);

    shader = glCreateShader(glShaderType);
    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);
    return shader;
}

void deleteShader(unsigned int shader) {
    glDeleteShader(shader);
}

unsigned int createShaderProgram(unsigned int* shaders, int count) {
    unsigned int program = glCreateProgram();
    for (int i = 0; i < count; i++) {
        glAttachShader(program, shaders[i]);
    }
    glLinkProgram(program);
    return program;
}

void useShaderProgram(unsigned int program) {
    glUseProgram(program);
}

void drawVertices() {
    glDrawArrays(GL_TRIANGLES, 0, 3);
}