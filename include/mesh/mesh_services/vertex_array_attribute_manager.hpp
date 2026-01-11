#ifndef VERTEX_ARRAY_ATTRIBUTE_MANAGER_HPP
#define VERTEX_ARRAY_ATTRIBUTE_MANAGER_HPP

#ifdef EMSCRIPTEN
    #include "dependencies/webgl_dependencies.hpp"
#else
    #include "dependencies/opengl_dependencies.hpp"
#endif

#include "enums/datatype/datatype.hpp"

#include <stddef.h>
#include <vector>
#include <unordered_map>

class VertexArrayAttributeManager {
    public:
        struct VertexArrayAttribute
        {
            int index;
            size_t size;
            Datatype type;
            bool normalised;
        };

    private:
        std::unordered_map<int, size_t> indexVectorMap;
        std::vector<VertexArrayAttribute> attributes;
        size_t stride = 0;

    public:
        VertexArrayAttributeManager();

        VertexArrayAttributeManager(const VertexArrayAttributeManager::VertexArrayAttribute* attributes, const size_t attributesSize);

        void upsertVertexArrayAttributes(const VertexArrayAttributeManager::VertexArrayAttribute* attributes, const size_t attributesSize);

        void setupVertexArrayAttributes(const unsigned int VAO);
};

#endif