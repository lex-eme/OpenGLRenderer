#include "pch.h"

#include "Mesh.h"

namespace Bottleneck {
    BufferLayout MeshVertex::s_layout = {
        BufferElement(ShaderDataType::Float3, "a_Position", false)
    };

    Mesh::Mesh(const Ref<VertexArray>& vertexArray/*, const Ref<Material>& material*/)
        : m_vertexArray(vertexArray)/*, m_material(material)*/ {
    }

    Mesh::Mesh(const Ref<VertexBuffer>& vertexBuffer, const Ref<IndexBuffer>& indexBuffer/*, const Ref<Material>& material*/)
        /*: m_material(material) */{
        m_vertexArray = VertexArray::Create();
        m_vertexArray->addVertexBuffer(vertexBuffer);
        m_vertexArray->setIndexBuffer(indexBuffer);
    }
}
