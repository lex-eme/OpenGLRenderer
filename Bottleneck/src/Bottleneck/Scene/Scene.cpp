#include "pch.h"

#include "Scene.h"

#include "Bottleneck/Scene/Components.h"
#include "Bottleneck/Renderer/Camera.h"
#include "Bottleneck/Renderer/Renderer.h"
#include "Bottleneck/Scene/Entity.h"
#include "Bottleneck/Renderer/Renderer2D.h"


namespace Bottleneck {
    Scene::Scene() {
        Ref<Shader> shader = Shader::Create("assets/shaders/Unlit.glsl");
        shader->setUniformBufferBinding("Camera", 0);
        m_material = CreateRef<Material>(shader);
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

    void Scene::onUpdateRuntime(Timestep timestep) {
        BN_PROFILE_FUNCTION();

        // Update scripts
        {
            m_registry.view<NativeScriptComponent>().each([=](auto entity, auto& nsc) {
                // TODO: Move to Scene::OnScenePlay
                if (!nsc.Instance) {
                    nsc.Instance = nsc.InstantiateScript();
                    nsc.Instance->m_entity = Entity{entity, this};

                    nsc.Instance->OnCreate();
                }

                nsc.Instance->OnUpdate(timestep);
            });
        }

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

    void Scene::onUpdateEditor(Timestep ts, const EditorCamera& camera) {
        Renderer::BeginScene(camera);

        const auto group = m_registry.group<TransformComponent>(entt::get<MeshRendererComponent>);
        for (const auto entity: group) {
            auto [transform, sprite] = group.get<TransformComponent, MeshRendererComponent>(entity);

            if (sprite.Mesh)
                Renderer::Submit(sprite.Mesh, m_material, transform.getTransform(), static_cast<int>(entity));
        }

        Renderer::EndScene();

        // Renderer2D::BeginScene(camera);
        //
        // const auto group = m_registry.group<TransformComponent>(entt::get<SpriteRendererComponent>);
        // for (const auto entity: group) {
        //     auto [transform, sprite] = group.get<TransformComponent, SpriteRendererComponent>(entity);
        //
        //     Renderer2D::DrawSprite(transform.getTransform(), sprite, static_cast<int>(entity));
        // }
        //
        // Renderer2D::EndScene();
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

    template<typename T>
    void Scene::onComponentAdded(Entity entity, T& component) {
        static_assert(false);
    }

    template<>
    void Scene::onComponentAdded<TransformComponent>(Entity entity, TransformComponent& component) {
    }

    template<>
    void Scene::onComponentAdded<CameraComponent>(Entity entity, CameraComponent& component) {
        if (m_viewportWidth > 0 && m_viewportHeight > 0) {
            component.Camera.setViewportSize(m_viewportWidth, m_viewportHeight);
        }
    }

    template<>
    void Scene::onComponentAdded<SpriteRendererComponent>(Entity entity, SpriteRendererComponent& component) {
    }

    template<>
    void Scene::onComponentAdded<MeshRendererComponent>(Entity entity, MeshRendererComponent& component) {
    }

    template<>
    void Scene::onComponentAdded<TagComponent>(Entity entity, TagComponent& component) {
    }

    template<>
    void Scene::onComponentAdded<NativeScriptComponent>(Entity entity, NativeScriptComponent& component) {
    }
}
