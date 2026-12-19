#pragma once
#include "Shader.h"
#include "Texture.h"
#include "Bottleneck/Core/Core.h"

namespace Bottleneck {
    class Material {
        friend class MaterialSerializer;
        friend class MaterialPanel;
        friend class MaterialLibrary;

        std::string m_name;
        std::filesystem::path m_path;
        Ref<Shader> m_shader;

        Ref<Texture2D> m_albedo;

    public:
        Material();
        explicit Material(const std::filesystem::path& path);
        Material(const Ref<Shader>& shader, const std::filesystem::path& path);
        ~Material() = default;

        void bind() const;

        void setShader(const Ref<Shader>& shader) { m_shader = shader; }

        void setAlbedo(const Ref<Texture2D>& albedo) { m_albedo = albedo; }

        [[nodiscard]] const Ref<Shader>& getShader() const { return m_shader; }
        [[nodiscard]] const std::filesystem::path& getPath() const { return m_path; }
        [[nodiscard]] const std::string& getName() const { return m_name; }
        void setName(const std::string& name) { m_name = name; }
    };

    class MaterialLibrary {
        inline static std::unordered_map<std::string, Ref<Material>> s_materials = {};

    public:
        static Ref<Material> Load(const std::filesystem::path& filepath);
        static void Clear();
    };
}
