#pragma once

#include "Bottleneck.h"
#include "Panels/ContentBrowserPanel.h"
#include "Panels/MaterialPanel.h"
#include "Panels/SceneHierarchyPanel.h"


namespace Bottleneck {
    class EditorLayer final : public Layer {
        EditorCamera m_editorCamera;
        std::filesystem::path m_editorScenePath;

        Ref<Framebuffer> m_framebuffer;
        Ref<Framebuffer> m_shadowMapFramebuffer;

        bool m_viewportFocused = false;
        bool m_viewportHovered = false;
        glm::vec2 m_viewportSize = {0.0f, 0.0f};
        glm::vec2 m_viewportBounds[2];

        Ref<Scene> m_activeScene;

        Entity m_hoveredEntity;

        int m_gizmoType = -1;
        bool m_gizmoLocal = true;
        bool m_mustRender = true;

        SceneHierarchyPanel m_sceneHierarchyPanel;
        ContentBrowserPanel m_contentBrowserPanel;
        MaterialPanel m_materialPanel;

    public:
        EditorLayer();

        void onAttach() override;
        void onDetach() override;
        void onUpdate(Timestep timestep) override;
        void onImGuiRender() override;
        void onEvent(Event& event) override;

    private:
        bool onKeyPressed(const KeyPressedEvent& event);
        bool onMouseButtonPressed(const MouseButtonPressedEvent& event);
        bool onWindowFocus(const WindowFocusEvent& event);

        void newScene();
        void openScene();
        void openScene(const std::filesystem::path& path);
        void SaveScene();
        void saveSceneAs();
        void serializeScene(const Ref<Scene>& scene, const std::filesystem::path& path);
    };
}
