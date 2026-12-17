#pragma once

#include <glm/glm.hpp>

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
        friend class MeshImporter;

        std::vector<Ref<VertexArray>> m_vertexArrays;
        std::vector<uint32_t> m_materialIndices;

    public:
        Mesh() = default;
        ~Mesh() = default;

        const std::vector<Ref<VertexArray>>& getVertexArrays() const { return m_vertexArrays; }
        const std::vector<uint32_t>& getMaterialIndices() const { return m_materialIndices; }

        void addVertexArray(const Ref<VertexArray>& vertexArray, const uint32_t materialIndex) {
            m_vertexArrays.push_back(vertexArray);
            m_materialIndices.push_back(materialIndex);
        }
    };
}
