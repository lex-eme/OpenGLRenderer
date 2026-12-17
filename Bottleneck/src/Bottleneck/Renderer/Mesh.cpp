#include "pch.h"

#include "Mesh.h"

namespace Bottleneck {
    BufferLayout MeshVertex::s_layout = {
        BufferElement(ShaderDataType::Float3, "a_Position", false),
        BufferElement(ShaderDataType::Float2, "a_TexCoord", false),
        BufferElement(ShaderDataType::Float3, "a_Normal", false)
    };

    Mesh::Mesh(const std::filesystem::path& path)
        : m_path(path) {
    }
}
