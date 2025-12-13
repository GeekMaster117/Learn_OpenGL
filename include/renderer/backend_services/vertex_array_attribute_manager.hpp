#ifndef VERTEX_ARRAY_ATTRIBUTE_MANAGER_HPP
#define VERTEX_ARRAY_ATTRIBUTE_MANAGER_HPP

#include <stddef.h>
#include <unordered_set>

#include <glad/glad.h>

class VertexArrayAttributeManager {
    public:
        struct VertexArrayAttribute
        {
            int index;
            size_t size;
            GLenum type;
            GLboolean normalised;

            bool operator==(const VertexArrayAttribute& other) const
            {
                return index == other.index;
            }
        };

    private:
        struct VertexArrayAttributeHash {
            std::size_t operator()(const VertexArrayAttribute& attr) const {
                return std::hash<int>()(attr.index);
            }
        };

        std::unordered_set<VertexArrayAttribute, VertexArrayAttributeHash> attributes;
        size_t stride = 0;

        static size_t sizeofGL(GLenum type);

    public:
        VertexArrayAttributeManager();

        VertexArrayAttributeManager(VertexArrayAttribute* attributes, size_t attributesSize);

        void upsertVertexArrayAttributes(VertexArrayAttribute* attributes, size_t attributesSize);

        void bindAttributes(unsigned int VAO);
};

#endif