#pragma once

#include "Bottleneck/Core/Core.h"
#include "Bottleneck/Core/Timestep.h"
#include "Bottleneck/Renderer/EditorCamera.h"
#include "Bottleneck/Renderer/Framebuffer.h"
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

        void onUpdateRuntime(Timestep ts, const EditorCamera& camera, const Ref<Framebuffer>& finalFramebuffer,
                             const Ref<Framebuffer>& shadowMapFramebuffer);

        void onUpdateEditor(Timestep ts, const EditorCamera& camera, const Ref<Framebuffer>& finalFramebuffer,
                            const Ref<Framebuffer>& shadowMapFramebuffer);

        void onViewportResize(uint32_t width, uint32_t height);

        Entity getPrimaryCameraEntity();
    };
}
