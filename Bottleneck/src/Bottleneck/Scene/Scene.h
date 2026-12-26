#pragma once

#include "Bottleneck/Core/Core.h"
#include "Bottleneck/Core/Timestep.h"
#include "Bottleneck/Renderer/EditorCamera.h"
#include "Bottleneck/Renderer/Material.h"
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

        Ref<Material> m_material;

    public:
        Scene();
        ~Scene() = default;

        Entity createEntity(const std::string& name = std::string());
        void destroyEntity(Entity entity);

        void cameraComponentAdded(entt::registry& reg, entt::entity entity);
        void meshRendererComponentAdded(entt::registry& reg, entt::entity entity);

        void onUpdateRuntime(Timestep ts);

        void onUpdateEditorBegin(const EditorCamera& camera, uint32_t shadowMapID);
        void onUpdateEditorShadow(Timestep ts);
        void onUpdateEditor(Timestep ts);

        void onViewportResize(uint32_t width, uint32_t height);

        Entity getPrimaryCameraEntity();
    };
}
