#pragma once

#include "Bottleneck/Core/Timestep.h"
#include "Bottleneck/Renderer/EditorCamera.h"
#include "entt/entt.hpp"

namespace Bottleneck {
    class Entity;

    class Scene {
        friend class Entity;
        friend class SceneHierarchyPanel;
        friend class SceneSerializer;

        entt::registry m_registry;
        uint32_t m_viewportWidth = 0;
        uint32_t m_viewportHeight = 0;

    public:
        Scene() = default;
        ~Scene() = default;

        Entity createEntity(const std::string& name = std::string());
        void destroyEntity(Entity entity);

        void onUpdateRuntime(Timestep ts);
        void onUpdateEditor(Timestep ts, EditorCamera& camera);
        void onViewportResize(uint32_t width, uint32_t height);

        Entity getPrimaryCameraEntity();

    private:
        template<typename T>
        void onComponentAdded(Entity entity, T& component);
    };
}
