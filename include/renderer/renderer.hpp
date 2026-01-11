#ifndef RENDERER_HPP
#define RENDERER_HPP

#include "enums/datatype/datatype.hpp"

#include <unordered_map>

class Renderer
{
    public:
        static void clearWindow(const float r, const float g, const float b, const float a);
        static void setViewport(const int x, const int y, const int width, const int height);

        static void drawTriangles(const int offset, const size_t count);
        static void drawElements(const int offset, const size_t count, const Datatype type);
};

#endif