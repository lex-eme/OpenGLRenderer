#pragma once

#include "Bottleneck/Core/Log.h"
#include "Bottleneck/Scene/Scene.h"

namespace Bottleneck {
    class Entity {
        entt::entity m_entityHandle = entt::null;
        Scene* m_scene = nullptr;

    public:
        Entity() = default;
        Entity(entt::entity handle, Scene* scene);
        Entity(const Entity& other) = default;

        template<typename T, typename... Args>
        T& addComponent(Args&&... args) {
            assert(!hasComponent<T>());
            T& component = m_scene->m_registry.emplace<T>(m_entityHandle, std::forward<Args>(args)...);
            m_scene->onComponentAdded<T>(*this, component);
            return component;
        }

        template<typename T>
        T& getComponent() {
            assert(hasComponent<T>());
            return m_scene->m_registry.get<T>(m_entityHandle);
        }

        template<typename T>
        bool hasComponent() const {
            return m_scene->m_registry.any_of<T>(m_entityHandle);
        }

        template<typename T>
        void removeComponent() const {
            assert(hasComponent<T>());
            m_scene->m_registry.remove<T>(m_entityHandle);
        }

        operator bool() const { return m_entityHandle != entt::null; }
        operator entt::entity() const { return m_entityHandle; }
        operator uint32_t() const { return static_cast<uint32_t>(m_entityHandle); }

        bool operator==(const Entity& other) const {
            return m_entityHandle == other.m_entityHandle && m_scene == other.m_scene;
        }

        bool operator!=(const Entity& other) const {
            return !(*this == other);
        }
    };
}
