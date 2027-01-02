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

    void Scene::onUpdateRuntime(Timestep timestep, const EditorCamera& camera, const Ref<Framebuffer>& finalFramebuffer,
                                const Ref<Framebuffer>& shadowMapFramebuffer) {
        const auto dirLightGroup = m_registry.group<DirectionalLightComponent>(entt::get<TransformComponent>);

        if (dirLightGroup.size() < 1) {
            Renderer::BeginScene(camera, finalFramebuffer, shadowMapFramebuffer);
        } else {
            for (const auto entity: dirLightGroup) {
                const auto& [dirLight, transform] = dirLightGroup.get(entity);

                const glm::vec3 direction = glm::normalize(
                    glm::quat(transform.Rotation) * glm::vec3(0.0f, 0.0f, -1.0f)); // local forward is -Z
                Renderer::BeginScene(camera, dirLight, direction, transform, finalFramebuffer, shadowMapFramebuffer);
                break;
            }
        }

        const auto group = m_registry.group<TransformComponent>(entt::get<MeshRendererComponent>);
        for (const auto entity: group) {
            auto [transform, meshRenderer] = group.get<TransformComponent, MeshRendererComponent>(entity);

            if (meshRenderer.Mesh) {
                Renderer::Submit(meshRenderer, transform.getTransform(), static_cast<int>(entity));
            }
        }

        Renderer::EndRuntimeScene();
    }

    void Scene::onUpdateEditor(Timestep ts, const EditorCamera& camera, const Ref<Framebuffer>& finalFramebuffer,
                               const Ref<Framebuffer>& shadowMapFramebuffer) {
        const auto dirLightGroup = m_registry.group<DirectionalLightComponent>(entt::get<TransformComponent>);

        if (dirLightGroup.size() < 1) {
            Renderer::BeginScene(camera, finalFramebuffer, shadowMapFramebuffer);
        } else {
            for (const auto entity: dirLightGroup) {
                const auto& [dirLight, transform] = dirLightGroup.get(entity);

                const glm::vec3 direction = glm::normalize(
                    glm::quat(transform.Rotation) * glm::vec3(0.0f, 0.0f, -1.0f)); // local forward is -Z
                Renderer::BeginScene(camera, dirLight, direction, transform, finalFramebuffer, shadowMapFramebuffer);
                break;
            }
        }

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
