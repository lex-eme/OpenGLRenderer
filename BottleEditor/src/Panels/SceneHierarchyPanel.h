#pragma once

#include "Bottleneck.h"

namespace Bottleneck {
    class SceneHierarchyPanel {
        Ref<Scene> m_context;
        Entity m_selectionContext;

    public:
        SceneHierarchyPanel() = default;
        SceneHierarchyPanel(const Ref<Scene>& scene);

        void setContext(const Ref<Scene>& scene);

        void onImGuiRender();
    private:
        void drawEntityNode(Entity entity);
        void drawComponents(Entity entity);
    };
}