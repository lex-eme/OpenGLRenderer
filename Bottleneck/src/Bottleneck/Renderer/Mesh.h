#pragma once

#include <glm/glm.hpp>
#include <filesystem>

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

        std::filesystem::path m_path;
        std::string m_name;

        std::vector<Ref<VertexArray>> m_vertexArrays;
        std::vector<uint32_t> m_materialIndices;
        std::vector<std::string> m_materialNames;

    public:
        Mesh(const std::filesystem::path& path);
        ~Mesh() = default;

        const std::filesystem::path& getPath() const { return m_path; }
        const std::string& getName() const { return m_name; }
        const std::vector<Ref<VertexArray>>& getVertexArrays() const { return m_vertexArrays; }
        const std::vector<uint32_t>& getMaterialIndices() const { return m_materialIndices; }
        const std::vector<std::string>& getMaterialNames() const { return m_materialNames; }

        void addVertexArray(const Ref<VertexArray>& vertexArray, const uint32_t materialIndex) {
            m_vertexArrays.push_back(vertexArray);
            m_materialIndices.push_back(materialIndex);
        }
    };

    class MeshLibrary {
        inline static std::unordered_map<std::string, Ref<Mesh>> s_meshes = {};

    public:
        static void Add(const Ref<Mesh>& mesh);
        static Ref<Mesh> Load(const std::filesystem::path& filepath);
        static Ref<Mesh> Get(const std::string& name);
        static void Clear();
    };
}
