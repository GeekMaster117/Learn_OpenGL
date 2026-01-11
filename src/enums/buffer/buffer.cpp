#include "enums/buffer/buffer.hpp"

#include <string>
#include <stdexcept>

GLenum getBufferTargetGLenum(const BufferTarget target)
{
    switch(target)
    {
        case BufferTarget::ARRAY_BUFFER:
            return GL_ARRAY_BUFFER;
        case BufferTarget::ELEMENT_ARRAY_BUFFER:
            return GL_ELEMENT_ARRAY_BUFFER;
        default:
            throw std::invalid_argument("Unknown Buffer Target: " + std::to_string(static_cast<int>(target)));
    }
}

GLenum getBufferUsageGLenum(const BufferUsage usage)
{
    switch(usage)
    {
        case BufferUsage::STATIC_DRAW:
            return GL_STATIC_DRAW;
        case BufferUsage::DYNAMIC_DRAW:
            return GL_DYNAMIC_DRAW;
        default:
            throw std::invalid_argument("Unknown Buffer Usage: " + std::to_string(static_cast<int>(usage)));
    }
}