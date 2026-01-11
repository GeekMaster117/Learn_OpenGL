#include "renderer/renderer.hpp"

#include <string>
#include <iostream>
#include <stdexcept>

void Renderer::clearWindow(const float r, const float g, const float b, const float a)
{
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT);
}

void Renderer::setViewport(const int x, const int y, const int width, const int height)
{
    glViewport(x, y, width, height);
}

void Renderer::drawTriangles(const int offset, const size_t count)
{
    glDrawArrays(GL_TRIANGLES, offset, static_cast<GLsizei>(count));
}

void Renderer::drawElements(const int offset, const size_t count, const Datatype type)
{
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(count), getDatatypeGLenum(type), reinterpret_cast<void*>(offset * getDatatypeSize(type)));
}