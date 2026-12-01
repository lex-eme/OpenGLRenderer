#include "pch.h"

#include "Scene.h"

#include "Bottleneck/Scene/Components.h"
#include "Bottleneck/Scene/Entity.h"
#include "Bottleneck/Renderer/Renderer2D.h"


namespace Bottleneck {

    Entity Scene::createEntity(const std::string& name) {
        Entity entity = { m_registry.create(), this };
        entity.addComponent<TransformComponent>();
        auto& tag = entity.addComponent<TagComponent>();
        tag.Tag = name.empty() ? "Entity" : name;
        return entity;
    }

    void Scene::onUpdate(Timestep timestep) {
        auto group = m_registry.group<TransformComponent>(entt::get<SpriteRendererComponent>);
        for (auto entity : group)
        {
            const auto& [transform, sprite] = group.get<TransformComponent, SpriteRendererComponent>(entity);

            Renderer2D::DrawQuad(transform, sprite.Color);
        }
    }
}
