#include "pch.h"

#include "Scene.h"

#include "Bottleneck/Scene/Components.h"
#include "Bottleneck/Renderer/Camera.h"
#include "Bottleneck/Scene/Entity.h"
#include "Bottleneck/Renderer/Renderer2D.h"


namespace Bottleneck {
    Entity Scene::createEntity(const std::string& name) {
        Entity entity = {m_registry.create(), this};
        entity.addComponent<TransformComponent>();
        auto& tag = entity.addComponent<TagComponent>();
        tag.Tag = name.empty() ? "Entity" : name;
        return entity;
    }

    void Scene::onUpdate(Timestep timestep) {
        // Update scripts
        {
            m_registry.view<NativeScriptComponent>().each([=](auto entity, auto& nsc)
            {
                // TODO: Move to Scene::OnScenePlay
                if (!nsc.Instance)
                {
                    nsc.Instance = nsc.InstantiateScript();
                    nsc.Instance->m_entity = Entity{ entity, this };

                    nsc.Instance->OnCreate();
                }

                nsc.Instance->OnUpdate(timestep);
            });
        }

        // Render 2D
        const Camera* mainCamera = nullptr;
        const glm::mat4* cameraTransform = nullptr; {
            const auto view = m_registry.view<CameraComponent, TransformComponent>();
            for (const auto entity: view) {
                auto [transform, camera] = view.get<TransformComponent, CameraComponent>(entity);

                if (camera.Primary) {
                    mainCamera = &camera.Camera;
                    cameraTransform = &transform.Transform;
                    break;
                }
            }
        }

        if (mainCamera) {
            Renderer2D::BeginScene(*mainCamera, *cameraTransform);

            const auto group = m_registry.group<TransformComponent>(entt::get<SpriteRendererComponent>);
            for (const auto entity: group) {
                auto [transform, sprite] = group.get<TransformComponent, SpriteRendererComponent>(entity);

                Renderer2D::DrawQuad(transform, sprite.Color);
            }

            Renderer2D::EndScene();
        }
    }

    void Scene::onViewportResize(const uint32_t width, const uint32_t height) {
        m_viewportWidth = width;
        m_ViewportHeight = height;

        // Resize our non-FixedAspectRatio cameras
        const auto view = m_registry.view<CameraComponent>();
        for (const auto entity: view) {
            auto& cameraComponent = view.get<CameraComponent>(entity);
            if (!cameraComponent.FixedAspectRatio) {
                cameraComponent.Camera.setViewportSize(width, height);
            }
        }
    }
}
