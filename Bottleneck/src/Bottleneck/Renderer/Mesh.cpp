#include "pch.h"

#include "Mesh.h"

#include "MeshImporter.h"

namespace Bottleneck {
    BufferLayout MeshVertex::s_layout = {
        BufferElement(ShaderDataType::Float3, "a_Position", false),
        BufferElement(ShaderDataType::Float2, "a_TexCoord", false),
        BufferElement(ShaderDataType::Float3, "a_Normal", false)
    };

    Mesh::Mesh(const std::filesystem::path& path)
        : m_path(path), m_name(path.filename().string()) {
    }

    void MeshLibrary::Add(const Ref<Mesh>& mesh) {
        s_meshes[mesh->getName()] = mesh;
    }

    Ref<Mesh> MeshLibrary::Load(const std::filesystem::path& filepath) {
        BN_PROFILE_FUNCTION();

        if (is_directory(filepath) || filepath.empty()) {
            BN_CORE_WARN("'{0}' is not a file", filepath.string());
            return nullptr;
        }

        if (s_meshes.contains(filepath.filename().string())) {
            return s_meshes[filepath.filename().string()];
        }

        Ref<Mesh> mesh = MeshImporter::Import(filepath);
        s_meshes[mesh->getName()] = mesh;
        return mesh;
    }

    Ref<Mesh> MeshLibrary::Get(const std::string& name) {
        if (s_meshes.contains(name)) {
            return s_meshes[name];
        }

        return nullptr;
    }

    void MeshLibrary::Clear() {
        BN_PROFILE_FUNCTION();

        s_meshes.clear();
    }
}
