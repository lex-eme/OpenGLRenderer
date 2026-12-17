#include "pch.h"

#include <yaml-cpp/yaml.h>

#include "MaterialSerializer.h"

namespace YAML {
    template<>
    struct convert<glm::vec3> {
        static Node encode(const glm::vec3& rhs);
        static bool decode(const Node& node, glm::vec3& rhs);
    };

    template<>
    struct convert<glm::vec4> {
        static Node encode(const glm::vec4& rhs);
        static bool decode(const Node& node, glm::vec4& rhs);
    };

    Emitter& operator<<(Emitter& out, const glm::vec3& v);

    Emitter& operator<<(Emitter& out, const glm::vec4& v);
}

namespace Bottleneck {
    MaterialSerializer::MaterialSerializer(const Ref<Material>& material)
        : m_material(material) {
    }

    void MaterialSerializer::serialize(std::filesystem::path& filepath) const {
        BN_PROFILE_FUNCTION();

        filepath.replace_extension(".mat");

        YAML::Emitter out;
        out << YAML::BeginMap;
        out << YAML::Key << "Material" << YAML::Value << m_material->m_name;

        // Shader
        out << YAML::Key << "Shader" << YAML::Value << YAML::BeginMap;
        if (m_material->getShader()) {
            out << YAML::Key << "Name" << YAML::Value << m_material->getShader()->getName();
            out << YAML::Key << "Path" << YAML::Value << m_material->getShader()->getPath().string();
        }
        out << YAML::EndMap;

        // Properties
        out << YAML::Key << "SavedProperties" << YAML::BeginMap;

        out << YAML::Key << "Ints" << YAML::Value << YAML::BeginSeq;
        for (auto& [name, value]: m_material->m_savedProperties.Ints) {
            out << YAML::BeginMap << YAML::Key << name << YAML::Value << value << YAML::EndMap;
        }
        out << YAML::EndSeq;

        out << YAML::Key << "Floats" << YAML::Value << YAML::BeginSeq;
        for (auto& [name, value]: m_material->m_savedProperties.Floats) {
            out << YAML::BeginMap << YAML::Key << name << YAML::Value << value << YAML::EndMap;
        }
        out << YAML::EndSeq;

        out << YAML::Key << "Vec3s" << YAML::Value << YAML::BeginSeq;
        for (auto& [name, value]: m_material->m_savedProperties.Float3s) {
            out << YAML::BeginMap << YAML::Key << name << YAML::Value << value << YAML::EndMap;
        }
        out << YAML::EndSeq;

        out << YAML::Key << "Vec4s" << YAML::Value << YAML::BeginSeq;
        for (auto& [name, value]: m_material->m_savedProperties.Float4s) {
            out << YAML::BeginMap << YAML::Key << name << YAML::Value << value << YAML::EndMap;
        }
        out << YAML::EndSeq;

        out << YAML::Key << "Textures2D" << YAML::Value << YAML::BeginSeq;
        for (auto& [name, value]: m_material->m_savedProperties.Textures) {
            out << YAML::BeginMap;
            out << YAML::Key << "Texture" << YAML::Value << YAML::BeginMap;
            out << YAML::Key << "Name" << YAML::Value << name;
            out << YAML::Key << "Path" << YAML::Value << value->getPath().string();
            out << YAML::EndMap;
            out << YAML::EndMap;
        }
        out << YAML::EndSeq;

        out << YAML::EndMap;

        std::ofstream fout(filepath);
        fout << out.c_str();
    }

    void MaterialSerializer::serializeRuntime(std::filesystem::path& filepath) {
        BN_CORE_ERROR("Material runtime serializer not implemented");
        assert(false);
    }

    bool MaterialSerializer::deserialize(const std::filesystem::path& filepath) const {
        BN_PROFILE_FUNCTION();

        YAML::Node data = YAML::LoadFile(filepath);
        if (!data["Material"]) {
            return false;
        }

        auto materialName = data["Material"].as<std::string>();
        BN_CORE_TRACE("Deserializing material '{0}'", materialName);
        m_material->m_name = materialName;

        // Shader
        auto shaderNode = data["Shader"];
        auto shaderName = shaderNode["Name"].as<std::string>();
        std::filesystem::path shaderPath = shaderNode["Path"].as<std::string>();

        if (!std::filesystem::exists(shaderPath)) {
            BN_CORE_WARN("Shader at path '{0}' doesn't exist", shaderPath.string());
            return false;
        }

        auto shader = ShaderLibrary::Load(shaderPath);
        m_material->setShader(shader);

        // Properties
        auto properties = data["SavedProperties"];

        // Ints
        if (properties["Ints"]) {
            for (auto Int: properties["Ints"]) {
                auto name = Int.first.as<std::string>();
                auto value = Int.second.as<int32_t>();
                m_material->setInt(name, value);
            }
        }

        // Floats
        if (properties["Floats"]) {
            for (auto Float: properties["Floats"]) {
                auto name = Float.first.as<std::string>();
                auto value = Float.second.as<float>();
                m_material->setFloat(name, value);
            }
        }

        // Vec3s
        if (properties["Vec3s"]) {
            for (auto Vec3: properties["Vec3s"]) {
                auto name = Vec3.first.as<std::string>();
                auto value = Vec3.second.as<glm::vec3>();
                m_material->setFloat3(name, value);
            }
        }

        // Vec4s
        if (properties["Vec4s"]) {
            for (auto Vec4: properties["Vec4s"]) {
                auto name = Vec4.first.as<std::string>();
                auto value = Vec4.second.as<glm::vec4>();
                m_material->setFloat4(name, value);
            }
        }

        // Textures2D
        if (properties["Textures2D"]) {
            for (auto Tex: properties["Textures2D"]) {
                auto tex = Tex["Texture"];
                auto name = tex["Name"].as<std::string>();
                std::filesystem::path path = tex["Path"].as<std::string>();

                if (!std::filesystem::exists(path)) {
                    BN_CORE_WARN("Texture at path '{0}' doesn't exist", path.string());
                    return false;
                }

                Ref<Texture2D> texture = TextureLibrary::Load(path);
                m_material->setTexture2D(name, texture);
            }
        }

        return true;
    }

    bool MaterialSerializer::deserializeRuntime(const std::filesystem::path& filepath) {
        BN_CORE_ERROR("Material runtime deserializer not implemented");
        assert(false);
    }
}
