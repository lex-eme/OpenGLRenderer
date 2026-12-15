#pragma once
#include "Shader.h"
#include "Texture.h"
#include "Bottleneck/Core/Core.h"

namespace Bottleneck {
    struct SavedProperties {
        std::unordered_map<std::string, int32_t> Ints;
        std::unordered_map<std::string, float> Floats;
        std::unordered_map<std::string, glm::vec3> Float3s;
        std::unordered_map<std::string, glm::vec4> Float4s;
        std::unordered_map<std::string, Ref<Texture2D>> Textures;
    };

    class Material {
        friend class MaterialSerializer;

        std::string m_name;
        Ref<Shader> m_shader;
        SavedProperties m_savedProperties;

    public:
        Material() = default;
        explicit Material(const std::string& name);
        Material(const Ref<Shader>& shader, const std::string& name);
        ~Material() = default;

        void bind() const;
        void bindUniforms();

        void setShader(const Ref<Shader>& shader) { m_shader = shader; }

        void setInt(const std::string& name, const int32_t value) { m_savedProperties.Ints[name] = value; }
        void setFloat(const std::string& name, const float value) { m_savedProperties.Floats[name] = value; }
        void setFloat3(const std::string& name, const glm::vec3& value) { m_savedProperties.Float3s[name] = value; }
        void setFloat4(const std::string& name, const glm::vec4& value) { m_savedProperties.Float4s[name] = value; }

        void setTexture2D(const std::string& name, const Ref<Texture2D>& value) {
            m_savedProperties.Textures[name] = value;
        }

        [[nodiscard]] const Ref<Shader>& getShader() const { return m_shader; }
        [[nodiscard]] const SavedProperties& getProperties() const { return m_savedProperties; }
        [[nodiscard]] const std::string& getName() const { return m_name; }
    };
}
