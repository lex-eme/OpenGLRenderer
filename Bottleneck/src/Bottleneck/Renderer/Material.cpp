#include "pch.h"

#include "Material.h"

#include "MaterialSerializer.h"

namespace Bottleneck {
    static Ref<Shader> GetShaderFromMaterialType(const MaterialType type) {
        std::filesystem::path shaderPath;

        switch (type) {
            case MaterialType::Unlit:
                shaderPath = "assets/shaders/Unlit.glsl";
                break;
            case MaterialType::Lit:
                shaderPath = "assets/shaders/Lit.glsl";
                break;
        }

        return ShaderLibrary::Load(shaderPath);
    }

    Material::Material(const MaterialType type)
        : m_type(type) {
        m_shader = GetShaderFromMaterialType(m_type);

        setDefaultTextures();
    }

    Material::Material(const std::filesystem::path& path, const MaterialType type)
        : m_name(path.filename().string()), m_path(path), m_type(type) {
        m_shader = GetShaderFromMaterialType(m_type);
        setDefaultTextures();
    }

    Material::Material(const Ref<Shader>& shader, const std::filesystem::path& path)
        : m_name(path.filename().string()), m_path(path), m_shader(shader) {
        setDefaultTextures();
    }

    void Material::bind() const {
        BN_PROFILE_FUNCTION();

        m_shader->bind();

        m_shader->setInt("u_Material.albedo", 0);
        m_albedo->bind(0);
        m_shader->setInt("u_Material.opacity", 1);
        m_opacity->bind(1);
        m_shader->setInt("u_Material.emissive", 2);
        m_emissive->bind(2);
        m_shader->setInt("u_Material.specular", 3);
        m_specular->bind(3);
        m_shader->setFloat("u_Material.shininess", m_shininess);
    }

    void Material::setType(const MaterialType type) {
        m_type = type;
        m_shader = GetShaderFromMaterialType(m_type);
    }

    void Material::setDefaultTextures() {
        m_albedo = TextureLibrary::Get("White");
        m_opacity = TextureLibrary::Get("White");
        m_emissive = TextureLibrary::Get("Black");
        m_specular = TextureLibrary::Get("Black");
    }

    void MaterialLibrary::Add(const std::string& name, const Ref<Material>& material) {
        s_materials[name] = material;
    }

    Ref<Material> MaterialLibrary::Load(const std::filesystem::path& filepath) {
        BN_PROFILE_FUNCTION();

        if (is_directory(filepath) || filepath.empty()) {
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

    Ref<Material> MaterialLibrary::Get(const std::string& name) {
        if (s_materials.contains(name)) {
            return s_materials[name];
        }

        return nullptr;
    }

    void MaterialLibrary::Clear() {
        BN_PROFILE_FUNCTION();

        s_materials.clear();
    }
}
