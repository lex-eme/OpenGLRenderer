#pragma once

#include "Bottleneck.h"
#include "Panels/SceneHierarchyPanel.h"


namespace Bottleneck {
    class EditorLayer final : public Layer {
        OrthographicCameraController m_cameraController;

        Ref<Texture2D> m_texture;
        Ref<Framebuffer> m_framebuffer;

        bool m_ViewportFocused = false;
        bool m_ViewportHovered = false;
        glm::vec2 m_ViewportSize = {0.0f, 0.0f};

        Ref<Scene> m_activeScene;
        Entity m_squareEntity;
        Entity m_cameraEntity;
        Entity m_secondCamera;

        bool m_primaryCamera = true;

        SceneHierarchyPanel m_sceneHierarchyPanel;

    public:
        EditorLayer();

        void onAttach() override;
        void onDetach() override;
        void onUpdate(Timestep timestep) override;
        void onImGuiRender() override;
        void onEvent(Event& event) override;
    };
}
