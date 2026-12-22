#pragma once
#include "Shader.h"
#include "Texture.h"
#include "Bottleneck/Core/Core.h"

namespace Bottleneck {
    enum class MaterialType { Unlit = 0, Lit = 1 };

    class Material {
        friend class MaterialSerializer;
        friend class MaterialPanel;
        friend class MaterialLibrary;

        std::string m_name;
        std::filesystem::path m_path;
        Ref<Shader> m_shader;

        Ref<Texture2D> m_albedo;
        Ref<Texture2D> m_opacity;
        Ref<Texture2D> m_emissive;
        Ref<Texture2D> m_specular;

        float m_shininess = 32.0f;

        MaterialType m_type = MaterialType::Unlit;

    public:
        Material(MaterialType type = MaterialType::Unlit);
        Material(const std::filesystem::path& path, MaterialType type = MaterialType::Unlit);
        Material(const Ref<Shader>& shader, const std::filesystem::path& path);
        ~Material() = default;

        void bind() const;

        void setShader(const Ref<Shader>& shader) { m_shader = shader; }

        void setAlbedo(const Ref<Texture2D>& albedo) { m_albedo = albedo; }
        void setOpacity(const Ref<Texture2D>& opacity) { m_opacity = opacity; }
        void setEmissive(const Ref<Texture2D>& emissive) { m_emissive = emissive; }
        void setSpecular(const Ref<Texture2D>& specular) { m_specular = specular; }

        [[nodiscard]] const Ref<Shader>& getShader() const { return m_shader; }
        [[nodiscard]] const std::filesystem::path& getPath() const { return m_path; }
        [[nodiscard]] const std::string& getName() const { return m_name; }
        [[nodiscard]] MaterialType getType() const { return m_type; }

        void setName(const std::string& name) { m_name = name; }
        void setType(MaterialType type);

    private:
        void setDefaultTextures();
    };

    class MaterialLibrary {
        inline static std::unordered_map<std::string, Ref<Material>> s_materials = {};

    public:
        static void Add(const std::string& name, const Ref<Material>& material);
        static Ref<Material> Load(const std::filesystem::path& filepath);
        static Ref<Material> Get(const std::string& name);
        static void Clear();
    };
}
