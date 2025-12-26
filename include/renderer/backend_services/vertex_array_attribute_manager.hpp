#ifndef VERTEX_ARRAY_ATTRIBUTE_MANAGER_HPP
#define VERTEX_ARRAY_ATTRIBUTE_MANAGER_HPP

#ifdef EMSCRIPTEN
    #include "dependencies/webgl_dependencies.hpp"
#else
    #include "dependencies/opengl_dependencies.hpp"
#endif

#include <stddef.h>
#include <vector>
#include <unordered_map>

class VertexArrayAttributeManager {
    public:
        struct VertexArrayAttribute
        {
            int index;
            size_t size;
            GLenum type;
            GLboolean normalised;
        };

    private:
        std::unordered_map<int, size_t> indexVectorMap;
        std::vector<VertexArrayAttribute> attributes;
        size_t stride = 0;

        static size_t sizeofGL(GLenum type);

    public:
        VertexArrayAttributeManager();

        VertexArrayAttributeManager(VertexArrayAttribute* attributes, size_t attributesSize);

        void upsertVertexArrayAttributes(VertexArrayAttribute* attributes, size_t attributesSize);

        void bindAttributes(unsigned int VAO);
};

#endif