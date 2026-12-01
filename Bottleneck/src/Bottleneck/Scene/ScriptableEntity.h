#pragma once
#include "Entity.h"

namespace Bottleneck {
    class ScriptableEntity {
        friend class Scene;

        Entity m_entity;

    public:
        virtual ~ScriptableEntity() {}

        template<typename T>
        T& getComponent() {
            return m_entity.getComponent<T>();
        }

    protected:
        virtual void OnCreate() {}
        virtual void OnDestroy() {}
        virtual void OnUpdate(Timestep ts) {}
    };
}
