#pragma once

#include "Bottleneck/Core/Timestep.h"
#include "entt/entt.hpp"

namespace Bottleneck {
    class Entity;

    class Scene {
        friend class Entity;

        entt::registry m_registry;

    public:
        Scene() = default;
        ~Scene() = default;

        Entity createEntity(const std::string& name = std::string());

        void onUpdate(Timestep timestep);
    };
}
