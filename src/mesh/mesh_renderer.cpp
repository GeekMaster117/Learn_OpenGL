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
    {
        if (this -> mesh -> getElementArrayBufferCount() > 0 && this -> mesh -> getIndicesDatatype() != Datatype::None)
            Renderer::drawElements(0, this -> mesh -> getElementArrayBufferCount(), this -> mesh -> getIndicesDatatype());
        else
            throw std::logic_error("Indexed draw on mesh without element array buffer");
    }
    else if (drawmode == Drawmode::NON_INDEXED)
    {
        if (this -> mesh -> getArrayBufferCount())
            Renderer::drawTriangles(0, this -> mesh -> getArrayBufferCount());
        else
            throw std::logic_error("Non Indexed draw on mesh without array buffer");
    }
    else
        throw std::invalid_argument("Unknown Drawmode: " + std::to_string(static_cast<int>(drawmode)));
}