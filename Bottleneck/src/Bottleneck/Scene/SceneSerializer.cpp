#include "pch.h"

#include <yaml-cpp/yaml.h>

#include "Bottleneck/Scene/SceneSerializer.h"

#include "Bottleneck/Renderer/MeshImporter.h"
#include "Bottleneck/Scene/Components.h"
#include "Bottleneck/Scene/Entity.h"


namespace YAML {
    template<>
    struct convert<glm::vec3> {
        static Node encode(const glm::vec3& rhs) {
            Node node;
            node.push_back(rhs.x);
            node.push_back(rhs.y);
            node.push_back(rhs.z);
            return node;
        }

        static bool decode(const Node& node, glm::vec3& rhs) {
            if (!node.IsSequence() || node.size() != 3)
                return false;

            rhs.x = node[0].as<float>();
            rhs.y = node[1].as<float>();
            rhs.z = node[2].as<float>();
            return true;
        }
    };

    template<>
    struct convert<glm::vec4> {
        static Node encode(const glm::vec4& rhs) {
            Node node;
            node.push_back(rhs.x);
            node.push_back(rhs.y);
            node.push_back(rhs.z);
            node.push_back(rhs.w);
            return node;
        }

        static bool decode(const Node& node, glm::vec4& rhs) {
            if (!node.IsSequence() || node.size() != 4)
                return false;

            rhs.x = node[0].as<float>();
            rhs.y = node[1].as<float>();
            rhs.z = node[2].as<float>();
            rhs.w = node[3].as<float>();
            return true;
        }
    };

    Emitter& operator<<(Emitter& out, const glm::vec3& v) {
        out << Flow;
        out << BeginSeq << v.x << v.y << v.z << EndSeq;
        return out;
    }

    Emitter& operator<<(Emitter& out, const glm::vec4& v) {
        out << Flow;
        out << BeginSeq << v.x << v.y << v.z << v.w << EndSeq;
        return out;
    }
}

namespace Bottleneck {
    SceneSerializer::SceneSerializer(const Ref<Scene>& scene)
        : m_scene(scene) {
    }

    static void SerializeEntity(YAML::Emitter& out, Entity entity) {
        out << YAML::BeginMap; // Entity
        out << YAML::Key << "Entity" << YAML::Value << "12837192831273"; // TODO: Entity ID goes here

        if (entity.hasComponent<TagComponent>()) {
            out << YAML::Key << "TagComponent";
            out << YAML::BeginMap; // TagComponent

            const auto& tag = entity.getComponent<TagComponent>().Tag;
            out << YAML::Key << "Tag" << YAML::Value << tag;

            out << YAML::EndMap; // TagComponent
        }

        if (entity.hasComponent<TransformComponent>()) {
            out << YAML::Key << "TransformComponent";
            out << YAML::BeginMap; // TransformComponent

            const auto& tc = entity.getComponent<TransformComponent>();
            out << YAML::Key << "Translation" << YAML::Value << tc.Translation;
            out << YAML::Key << "Rotation" << YAML::Value << tc.Rotation;
            out << YAML::Key << "Scale" << YAML::Value << tc.Scale;

            out << YAML::EndMap; // TransformComponent
        }

        if (entity.hasComponent<CameraComponent>()) {
            out << YAML::Key << "CameraComponent";
            out << YAML::BeginMap; // CameraComponent

            const auto& cameraComponent = entity.getComponent<CameraComponent>();
            const auto& camera = cameraComponent.Camera;

            out << YAML::Key << "Camera" << YAML::Value;
            out << YAML::BeginMap; // Camera
            out << YAML::Key << "ProjectionType" << YAML::Value << static_cast<int>(camera.getProjectionType());
            out << YAML::Key << "PerspectiveFOV" << YAML::Value << camera.getPerspectiveVerticalFOV();
            out << YAML::Key << "PerspectiveNear" << YAML::Value << camera.getPerspectiveNearClip();
            out << YAML::Key << "PerspectiveFar" << YAML::Value << camera.getPerspectiveFarClip();
            out << YAML::Key << "OrthographicSize" << YAML::Value << camera.getOrthographicSize();
            out << YAML::Key << "OrthographicNear" << YAML::Value << camera.getOrthographicNearClip();
            out << YAML::Key << "OrthographicFar" << YAML::Value << camera.getOrthographicFarClip();
            out << YAML::EndMap; // Camera

            out << YAML::Key << "Primary" << YAML::Value << cameraComponent.Primary;
            out << YAML::Key << "FixedAspectRatio" << YAML::Value << cameraComponent.FixedAspectRatio;

            out << YAML::EndMap; // CameraComponent
        }

        if (entity.hasComponent<SpriteRendererComponent>()) {
            out << YAML::Key << "SpriteRendererComponent";
            out << YAML::BeginMap; // SpriteRendererComponent

            auto& spriteRendererComponent = entity.getComponent<SpriteRendererComponent>();
            out << YAML::Key << "Color" << YAML::Value << spriteRendererComponent.Color;

            out << YAML::EndMap; // SpriteRendererComponent
        }

        if (entity.hasComponent<MeshRendererComponent>()) {
            out << YAML::Key << "MeshRendererComponent";
            out << YAML::BeginMap; // MeshRendererComponent

            const auto& meshRendererComponent = entity.getComponent<MeshRendererComponent>();
            out << YAML::Key << "Mesh" << YAML::Value << meshRendererComponent.Mesh->getPath().string();
            out << YAML::Key << "Materials" << YAML::Value;

            out << YAML::BeginSeq;
            for (auto& mat : meshRendererComponent.Materials) {
                out << YAML::Value << mat->getPath().string();
            }
            out << YAML::EndSeq;

            out << YAML::EndMap; // MeshRendererComponent
        }

        if (entity.hasComponent<DirectionalLightComponent>()) {
            out << YAML::Key << "DirectionalLightComponent";
            out << YAML::BeginMap; // DirectionalLightComponent

            const auto& directionalLightComponent = entity.getComponent<DirectionalLightComponent>();
            out << YAML::Key << "Color" << YAML::Value << directionalLightComponent.Color;
            out << YAML::Key << "Intensity" << YAML::Value << directionalLightComponent.Intensity;
            out << YAML::Key << "Distance" << YAML::Value << directionalLightComponent.Distance;
            out << YAML::Key << "Right" << YAML::Value << directionalLightComponent.Right;
            out << YAML::Key << "Top" << YAML::Value << directionalLightComponent.Top;
            out << YAML::Key << "Near" << YAML::Value << directionalLightComponent.Near;
            out << YAML::Key << "Far" << YAML::Value << directionalLightComponent.Far;

            out << YAML::EndMap; // DirectionalLightComponent
        }

        out << YAML::EndMap; // Entity
    }

    void SceneSerializer::serialize(const std::filesystem::path& filepath) const {
        BN_PROFILE_FUNCTION();

        YAML::Emitter out;
        out << YAML::BeginMap;
        out << YAML::Key << "Scene" << YAML::Value << "Untitled";
        out << YAML::Key << "Entities" << YAML::Value << YAML::BeginSeq;
        m_scene->m_registry.view<entt::entity>().each([&](auto entityID) {
            const Entity entity = {entityID, m_scene.get()};
            if (!entity)
                return;

            SerializeEntity(out, entity);
        });
        out << YAML::EndSeq;
        out << YAML::EndMap;

        std::ofstream fout(filepath);
        fout << out.c_str();
    }

    void SceneSerializer::serializeRuntime(const std::filesystem::path& filepath) {
        BN_CORE_ERROR("Scene runtime serializer not implemented");
        assert(false);
    }

    bool SceneSerializer::deserialize(const std::filesystem::path& filepath) const {
        BN_PROFILE_FUNCTION();

        YAML::Node data = YAML::LoadFile(filepath.string());
        if (!data["Scene"])
            return false;

        auto sceneName = data["Scene"].as<std::string>();
        BN_CORE_TRACE("Deserializing scene '{0}'", sceneName);

        auto entities = data["Entities"];
        if (entities) {
            for (auto entity: entities) {
                uint64_t uuid = entity["Entity"].as<uint64_t>(); // TODO

                std::string name;
                auto tagComponent = entity["TagComponent"];
                if (tagComponent)
                    name = tagComponent["Tag"].as<std::string>();

                BN_CORE_TRACE("Deserialized entity with ID = {0}, name = {1}", uuid, name);

                Entity deserializedEntity = m_scene->createEntity(name);

                auto transformComponent = entity["TransformComponent"];
                if (transformComponent) {
                    // Entities always have transforms (added during entity creation)
                    auto& tc = deserializedEntity.getComponent<TransformComponent>();
                    tc.Translation = transformComponent["Translation"].as<glm::vec3>();
                    tc.Rotation = transformComponent["Rotation"].as<glm::vec3>();
                    tc.Scale = transformComponent["Scale"].as<glm::vec3>();
                }

                auto cameraComponent = entity["CameraComponent"];
                if (cameraComponent) {
                    auto& cc = deserializedEntity.addComponent<CameraComponent>();

                    YAML::Node cameraProps = cameraComponent["Camera"];
                    cc.Camera.setProjectionType((SceneCamera::ProjectionType) cameraProps["ProjectionType"].as<int>());

                    cc.Camera.setPerspectiveVerticalFOV(cameraProps["PerspectiveFOV"].as<float>());
                    cc.Camera.setPerspectiveNearClip(cameraProps["PerspectiveNear"].as<float>());
                    cc.Camera.setPerspectiveFarClip(cameraProps["PerspectiveFar"].as<float>());

                    cc.Camera.setOrthographicSize(cameraProps["OrthographicSize"].as<float>());
                    cc.Camera.setOrthographicNearClip(cameraProps["OrthographicNear"].as<float>());
                    cc.Camera.setOrthographicFarClip(cameraProps["OrthographicFar"].as<float>());

                    cc.Primary = cameraComponent["Primary"].as<bool>();
                    cc.FixedAspectRatio = cameraComponent["FixedAspectRatio"].as<bool>();
                }

                auto spriteRendererComponent = entity["SpriteRendererComponent"];
                if (spriteRendererComponent) {
                    auto& src = deserializedEntity.addComponent<SpriteRendererComponent>();
                    src.Color = spriteRendererComponent["Color"].as<glm::vec4>();
                }

                auto meshRendererComponent = entity["MeshRendererComponent"];
                if (meshRendererComponent) {
                    auto mesh = MeshImporter::Import(meshRendererComponent["Mesh"].as<std::string>());
                    auto& src = deserializedEntity.addComponent<MeshRendererComponent>(mesh);

                    if (meshRendererComponent["Materials"].size() == mesh->getMaterialIndices().size()) {
                        int index = 0;
                        for (auto mat : meshRendererComponent["Materials"]) {
                            src.Materials[index] = MaterialLibrary::Load(mat.as<std::string>());
                            index += 1;
                        }
                    }
                }

                auto directionalLightComponent = entity["DirectionalLightComponent"];
                if (directionalLightComponent) {
                    auto& src = deserializedEntity.addComponent<DirectionalLightComponent>();
                    src.Color = directionalLightComponent["Color"].as<glm::vec3>();
                    src.Intensity = directionalLightComponent["Intensity"].as<glm::vec3>();
                    src.Distance = directionalLightComponent["Distance"].as<float>();
                    src.Right = directionalLightComponent["Right"].as<float>();
                    src.Top = directionalLightComponent["Top"].as<float>();
                    src.Near = directionalLightComponent["Near"].as<float>();
                    src.Far = directionalLightComponent["Far"].as<float>();
                }
            }
        }

        return true;
    }

    bool SceneSerializer::deserializeRuntime(const std::filesystem::path& filepath) {
        BN_CORE_ERROR("Scene runtime deserializer not implemented");
        assert(false);
        return false;
    }
}
