#ifndef MESH_HPP
#define MESH_HPP

#ifdef EMSCRIPTEN
    #include "dependencies/webgl_dependencies.hpp"
#else
    #include "dependencies/opengl_dependencies.hpp"
#endif

class Mesh
{
    private:
        GLuint VBO;
        GLuint VAO;
        float* vertices;
        size_t size;

    public:
        Mesh();

        void setVertices(float* vertices, size_t size);
};

#endif