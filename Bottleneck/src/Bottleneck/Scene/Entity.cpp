#include "Entity.h"

namespace Bottleneck {
    Entity::Entity(const entt::entity handle, Scene* scene)
        : m_entityHandle(handle), m_scene(scene) {
    }
}
