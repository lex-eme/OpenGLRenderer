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

        [[nodiscard]] Entity getSelectedEntity() const { return m_selectionContext; }
        void setSelectedEntity(const Entity entity) { m_selectionContext = entity; }

    private:
        template<typename T>
        void displayAddComponentEntry(const std::string& entryName);

        void drawEntityNode(Entity entity);
        void drawComponents(Entity entity);
    };
}
