#pragma once

#include "Bottleneck.h"
#include "Panels/ContentBrowserPanel.h"
#include "Panels/SceneHierarchyPanel.h"


namespace Bottleneck {
    class EditorLayer final : public Layer {
        OrthographicCameraController m_cameraController;
        EditorCamera m_editorCamera;

        Ref<Texture2D> m_texture;
        Ref<Framebuffer> m_framebuffer;

        bool m_viewportFocused = false;
        bool m_viewportHovered = false;
        glm::vec2 m_viewportSize = {0.0f, 0.0f};
        glm::vec2 m_viewportBounds[2];

        Ref<Scene> m_activeScene;
        Entity m_firstCamera;

        Entity m_hoveredEntity;

        int m_gizmoType = -1;
        bool m_gizmoLocal = true;

        SceneHierarchyPanel m_sceneHierarchyPanel;
        ContentBrowserPanel m_ContentBrowserPanel;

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

        void newScene();
        void openScene();
        void openScene(const std::filesystem::path& path);
        void saveSceneAs() const;
    };
}
