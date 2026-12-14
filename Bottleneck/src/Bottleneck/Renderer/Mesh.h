#pragma once

#include "VertexArray.h"
#include "Buffer.h"

namespace Bottleneck {
    struct MeshVertex {
        static BufferLayout s_layout;

        glm::vec3 Position{};
        glm::vec2 TexCoord{};
        glm::vec3 Normal{};
    };

    class Mesh {
        Ref<VertexArray> m_vertexArray;

    public:
        Mesh() = default;
        Mesh(const Ref<VertexArray>& vertexArray);
        Mesh(const Ref<VertexBuffer>& vertexBuffer,
             const Ref<IndexBuffer>& indexBuffer);
        ~Mesh() = default;

        const Ref<VertexArray>& getVertexArray() const { return m_vertexArray; }
    };
}
