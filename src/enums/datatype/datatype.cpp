#include "enums/datatype/datatype.hpp"

#include <string>
#include <stdexcept>

GLenum getDatatypeGLenum(const Datatype type)
{
    switch (type) {
        case Datatype::FLOAT:
            return GL_FLOAT;
        case Datatype::INT:
            return GL_INT;
        case Datatype::UNSIGNED_INT:
            return GL_UNSIGNED_INT;
        case Datatype::BYTE:
            return GL_BYTE;
        case Datatype::UNSIGNED_BYTE:
            return GL_UNSIGNED_BYTE;
        default:
            throw std::invalid_argument("Unknown datatype: " + std::to_string(static_cast<int>(type)));
    }
}

size_t getDatatypeSize(const Datatype type)
{
    switch (type) {
        case Datatype::FLOAT:
            return sizeof(float);
        case Datatype::INT:
            return sizeof(int);
        case Datatype::UNSIGNED_INT:
            return sizeof(unsigned int);
        case Datatype::BYTE:
            return sizeof(char);
        case Datatype::UNSIGNED_BYTE:
            return sizeof(unsigned char);
        default:
            throw std::invalid_argument("Unknown datatype: " + std::to_string(static_cast<int>(type)));
    }
}