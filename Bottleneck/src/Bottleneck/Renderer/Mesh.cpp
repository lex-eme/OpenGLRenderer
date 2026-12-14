#include "pch.h"

#include "Mesh.h"

namespace Bottleneck {
    BufferLayout MeshVertex::s_layout = {
        BufferElement(ShaderDataType::Float3, "a_Position", false),
        BufferElement(ShaderDataType::Float2, "a_TexCoord", false),
        BufferElement(ShaderDataType::Float3, "a_Normal", false)
    };

    Mesh::Mesh(const Ref<VertexArray>& vertexArray)
        : m_vertexArray(vertexArray) {
    }

    Mesh::Mesh(const Ref<VertexBuffer>& vertexBuffer, const Ref<IndexBuffer>& indexBuffer) {
        m_vertexArray = VertexArray::Create();
        m_vertexArray->addVertexBuffer(vertexBuffer);
        m_vertexArray->setIndexBuffer(indexBuffer);
    }
}
