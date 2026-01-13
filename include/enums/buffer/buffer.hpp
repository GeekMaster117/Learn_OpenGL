#ifndef BUFFER_HPP
#define BUFFER_HPP

#ifdef EMSCRIPTEN
    #include "dependencies/webgl_dependencies.hpp"
#else
    #include "dependencies/opengl_dependencies.hpp"
#endif

enum class BufferTarget
{
    None,
    ARRAY_BUFFER,
    ELEMENT_ARRAY_BUFFER
};

enum class BufferUsage
{
    None,
    STATIC_DRAW,
    DYNAMIC_DRAW
};

GLenum getBufferTargetGLenum(const BufferTarget target);
GLenum getBufferUsageGLenum(const BufferUsage usage);

#endif