#ifndef DATATYPE_HPP
#define DATATYPE_HPP

#ifdef EMSCRIPTEN
    #include "dependencies/webgl_dependencies.hpp"
#else
    #include "dependencies/opengl_dependencies.hpp"
#endif

enum class Datatype
{
    None,
    FLOAT,
    INT,
    UNSIGNED_INT,
    BYTE,
    UNSIGNED_BYTE
};

GLenum getDatatypeGLenum(const Datatype type);
size_t getDatatypeSize(const Datatype type);

#endif