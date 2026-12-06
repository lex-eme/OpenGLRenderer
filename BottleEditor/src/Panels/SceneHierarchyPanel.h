#pragma once

#include "Bottleneck.h"

namespace Bottleneck {
    class SceneHierarchyPanel {
        Ref<Scene> m_context;
        Entity m_selectionContext;

    public:
        SceneHierarchyPanel() = default;
        SceneHierarchyPanel(const Ref<Scene>& context);

        void setContext(const Ref<Scene>& context);

        void onImGuiRender();

        Entity getSelectedEntity() const { return m_selectionContext; }

    private:
        void drawEntityNode(Entity entity);
        void drawComponents(Entity entity);
    };
}
