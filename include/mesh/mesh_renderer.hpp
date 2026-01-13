#ifndef MESH_RENDERER_HPP
#define MESH_RENDERER_HPP

#include "mesh/mesh.hpp"
#include "shader/shader.hpp"
#include "enums/drawmode/drawmode.hpp"

class MeshRenderer
{
    private:
        Mesh* mesh;
        Shader* shader;

    public:
        MeshRenderer(Mesh* mesh, Shader* shader);

        void render(const Drawmode drawmode) const;
};

#endif