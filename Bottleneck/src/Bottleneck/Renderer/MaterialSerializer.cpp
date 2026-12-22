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

        // Shader
        out << YAML::Key << "Material" << YAML::Value << YAML::BeginMap;
        out << YAML::Key << "Name" << YAML::Value << m_material->m_name;
        out << YAML::Key << "Type" << YAML::Value << static_cast<int>(m_material->m_type);
        out << YAML::EndMap;

        if (m_material->m_albedo) {
            out << YAML::Key << "Albedo" << YAML::Value << m_material->m_albedo->getPath().string();
        }

        if (m_material->m_opacity) {
            out << YAML::Key << "Opacity" << YAML::Value << m_material->m_opacity->getPath().string();
        }

        if (m_material->m_emissive) {
            out << YAML::Key << "Emissive" << YAML::Value << m_material->m_emissive->getPath().string();
        }

        std::ofstream fout(filepath);
        fout << out.c_str();
    }

    void MaterialSerializer::serializeRuntime(std::filesystem::path& filepath) {
        BN_CORE_ERROR("Material runtime serializer not implemented");
        assert(false);
    }

    bool MaterialSerializer::deserialize(const std::filesystem::path& filepath) const {
        BN_PROFILE_FUNCTION();

        YAML::Node data = YAML::LoadFile(filepath.string());
        if (!data["Material"]) {
            return false;
        }

        auto material = data["Material"];
        auto name = material["Name"].as<std::string>();
        BN_CORE_TRACE("Deserializing material '{0}'", name);
        m_material->m_name = name;
        int type = material["Type"].as<int>();
        m_material->setType(static_cast<MaterialType>(type));

        // Properties
        if (auto albedoNode = data["Albedo"]) {
            std::filesystem::path albedoPath = albedoNode.as<std::string>();
            m_material->m_albedo = TextureLibrary::Load(albedoPath);
        }

        if (auto opacityNode = data["Opacity"]) {
            std::filesystem::path opacityPath = opacityNode.as<std::string>();
            m_material->m_opacity = TextureLibrary::Load(opacityPath);
        }

        if (auto opacityNode = data["Emissive"]) {
            std::filesystem::path emissivePath = opacityNode.as<std::string>();
            m_material->m_emissive = TextureLibrary::Load(emissivePath);
        }


        return true;
    }

    bool MaterialSerializer::deserializeRuntime(const std::filesystem::path& filepath) {
        BN_CORE_ERROR("Material runtime deserializer not implemented");
        assert(false);
        return false;
    }
}
