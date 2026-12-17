#include "pch.h"

#include "Material.h"

#include "MaterialSerializer.h"

namespace Bottleneck {
    Material::Material() {
        m_shader = ShaderLibrary::Load("assets/shaders/Unlit.glsl");
    }

    Material::Material(const std::filesystem::path& path)
        : m_name(path.filename().string()), m_path(path) {
        m_shader = ShaderLibrary::Load("assets/shaders/Unlit.glsl");
    }

    Material::Material(const Ref<Shader>& shader, const std::filesystem::path& path)
        : m_name(path.filename().string()), m_path(path), m_shader(shader) {
        // TODO: find a better way to set this up
        m_shader->setInt("u_Material.albedo", 0);
    }

    void Material::bind() const {
        m_shader->bind();
    }

    void Material::bindUniforms() {
        for (auto& [name, value]: m_savedProperties.Ints) {
            m_shader->setInt(name, value);
        }

        for (auto& [name, value]: m_savedProperties.Floats) {
            m_shader->setFloat(name, value);
        }

        for (auto& [name, value]: m_savedProperties.Float3s) {
            m_shader->setFloat3(name, value);
        }

        for (auto& [name, value]: m_savedProperties.Float4s) {
            m_shader->setFloat4(name, value);
        }

        int index = 0;
        for (const auto& value: m_savedProperties.Textures | std::views::values) {
            value->bind(index);
            index += 1;
        }
    }

    Ref<Material> MaterialLibrary::Load(const std::filesystem::path& filepath) {
        if (is_directory(filepath)) {
            BN_CORE_WARN("'{0}' is not a file", filepath.string());
            return nullptr;
        }

        if (s_materials.contains(filepath.filename().string())) {
            BN_CORE_INFO("Material '{0}' is already loaded", filepath.string());
            return s_materials[filepath.filename().string()];
        }

        if (filepath.extension() != ".mat") {
            BN_CORE_WARN("Failed to load material from path: '{0}'. Only '.mat' files supported", filepath.string());
            return nullptr;
        }

        Ref<Material> material = CreateRef<Material>(filepath);
        const MaterialSerializer serializer(material);
        if (!serializer.deserialize(filepath)) {
            BN_CORE_ERROR("Failed to deserialize '{0}'", filepath.string());
            return nullptr;
        }

        BN_CORE_INFO("Add material '{0}' to library", material->getName());
        s_materials[filepath.filename().string()] = material;
        return material;
    }
}
