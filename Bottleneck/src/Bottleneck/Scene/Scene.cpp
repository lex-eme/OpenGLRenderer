#include "pch.h"

#include "Scene.h"

#include "Bottleneck/Scene/Components.h"
#include "Bottleneck/Renderer/Camera.h"
#include "Bottleneck/Renderer/MaterialSerializer.h"
#include "Bottleneck/Renderer/Renderer.h"
#include "Bottleneck/Scene/Entity.h"
#include "Bottleneck/Renderer/Renderer2D.h"


namespace Bottleneck {
    Scene::Scene() {
        m_material = CreateRef<Material>();
        m_material->setName("Scene");
        m_material->setShader(ShaderLibrary::Load("assets/shaders/Lit.glsl"));

        const Ref<Texture2D> texture = Texture2D::Create("Cyan", 1, 1);
        uint32_t cyanTextureData = 0xffff00ff;
        texture->setData(&cyanTextureData, sizeof(uint32_t));
        TextureLibrary::Add(texture);
        m_material->setAlbedo(texture);
        m_material->setOpacity(texture);

        m_registry.on_construct<CameraComponent>().connect<&Scene::cameraComponentAdded>(this);
        m_registry.on_construct<MeshRendererComponent>().connect<&Scene::meshRendererComponentAdded>(this);
    }

    Entity Scene::createEntity(const std::string& name) {
        BN_PROFILE_FUNCTION();

        Entity entity = {m_registry.create(), this};
        entity.addComponent<TransformComponent>();
        auto& tag = entity.addComponent<TagComponent>();
        tag.Tag = name.empty() ? "Entity" : name;
        return entity;
    }

    void Scene::destroyEntity(const Entity entity) {
        BN_PROFILE_FUNCTION();

        m_registry.destroy(entity);
    }

    void Scene::cameraComponentAdded(entt::registry& reg, const entt::entity entity) {
        auto& cameraComp = m_registry.get<CameraComponent>(entity);
        if (m_viewportWidth > 0 && m_viewportHeight > 0) {
            cameraComp.Camera.setViewportSize(m_viewportWidth, m_viewportHeight);
        }
    }

    void Scene::meshRendererComponentAdded(entt::registry& reg, const entt::entity entity) {
        BN_CORE_INFO("Mesh Render Component added");
        auto& component = m_registry.get<MeshRendererComponent>(entity);
        for (int i = 0; i < component.Mesh->getMaterialIndices().size(); i += 1) {
            component.Materials.push_back(m_material);
        }
    }

    void Scene::onUpdateRuntime(Timestep timestep) {
        BN_PROFILE_FUNCTION();

        // Render 2D
        const Camera* mainCamera = nullptr;
        glm::mat4 cameraTransform; {
            const auto view = m_registry.view<CameraComponent, TransformComponent>();
            for (const auto entity: view) {
                auto [transform, camera] = view.get<TransformComponent, CameraComponent>(entity);

                if (camera.Primary) {
                    mainCamera = &camera.Camera;
                    cameraTransform = transform.getTransform();
                    break;
                }
            }
        }

        if (mainCamera) {
            Renderer2D::BeginScene(*mainCamera, cameraTransform);

            const auto group = m_registry.group<TransformComponent>(entt::get<SpriteRendererComponent>);
            for (const auto entity: group) {
                auto [transform, sprite] = group.get<TransformComponent, SpriteRendererComponent>(entity);

                Renderer2D::DrawSprite(transform.getTransform(), sprite, static_cast<int>(entity));
            }

            Renderer2D::EndScene();
        }
    }

    void Scene::onUpdateEditorBegin(const EditorCamera& camera, const uint32_t shadowMapID) {
        const auto dirLightGroup = m_registry.group<DirectionalLightComponent>(entt::get<TransformComponent>);

        if (dirLightGroup.size() < 1) {
            Renderer::BeginScene(camera);
        } else {
            for (const auto entity: dirLightGroup) {
                const auto& [dirLight, transform] = dirLightGroup.get(entity);

                const glm::vec3 direction = glm::normalize(
                    glm::quat(transform.Rotation) * glm::vec3(0.0f, 0.0f, -1.0f)); // local forward is -Z
                Renderer::BeginScene(camera, dirLight, direction, transform, shadowMapID);
                break;
            }
        }
    }

    void Scene::onUpdateEditorShadow(Timestep ts) {
        const auto group = m_registry.group<TransformComponent>(entt::get<MeshRendererComponent>);
        for (const auto entity: group) {
            auto [transform, meshRenderer] = group.get<TransformComponent, MeshRendererComponent>(entity);

            if (meshRenderer.Mesh) {
                Renderer::SubmitForShadow(meshRenderer, transform.getTransform());
            }
        }
    }

    void Scene::onUpdateEditor(Timestep ts) {
        const auto group = m_registry.group<TransformComponent>(entt::get<MeshRendererComponent>);
        for (const auto entity: group) {
            auto [transform, meshRenderer] = group.get<TransformComponent, MeshRendererComponent>(entity);

            if (meshRenderer.Mesh) {
                Renderer::Submit(meshRenderer, transform.getTransform(), static_cast<int>(entity));
            }
        }

        Renderer::EndScene();
    }

    void Scene::onViewportResize(const uint32_t width, const uint32_t height) {
        BN_PROFILE_FUNCTION();

        m_viewportWidth = width;
        m_viewportHeight = height;

        // Resize our non-FixedAspectRatio cameras
        const auto view = m_registry.view<CameraComponent>();
        for (const auto entity: view) {
            auto& cameraComponent = view.get<CameraComponent>(entity);
            if (!cameraComponent.FixedAspectRatio) {
                cameraComponent.Camera.setViewportSize(width, height);
            }
        }
    }

    Entity Scene::getPrimaryCameraEntity() {
        const auto view = m_registry.view<CameraComponent>();
        for (const auto entity: view) {
            const auto& camera = view.get<CameraComponent>(entity);
            if (camera.Primary)
                return Entity{entity, this};
        }
        return {};
    }
}
