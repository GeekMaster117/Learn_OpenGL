#include "mesh/mesh_renderer.hpp"

#include "renderer/renderer.hpp"

#include <string>
#include <stdexcept>

MeshRenderer::MeshRenderer(Mesh* mesh, Shader* shader)
{
    this -> mesh = mesh;
    this -> shader = shader;
}

void MeshRenderer::render(const Drawmode drawmode) const
{
    this -> shader -> use();
    this -> mesh -> bindMesh();

    if (drawmode == Drawmode::INDEXED)
        Renderer::drawElements(0, this -> mesh -> getElementArrayBufferCount(), this -> mesh -> getIndicesDatatype());
    else if (drawmode == Drawmode::NON_INDEXED)
        Renderer::drawTriangles(0, this -> mesh -> getArrayBufferCount());
    else
        throw std::invalid_argument("Unknown Drawmode: " + std::to_string(static_cast<int>(drawmode)));
}