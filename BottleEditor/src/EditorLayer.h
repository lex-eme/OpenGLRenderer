#pragma once

#include "Bottleneck.h"


namespace Bottleneck {
    class EditorLayer final : public Layer {
        OrthographicCameraController m_cameraController;

        // Temp
        Ref<VertexArray> m_vertexArray;
        Ref<Texture2D> m_texture;
        Ref<Framebuffer> m_framebuffer;

        glm::vec4 m_color{0.8f, 0.2f, 0.3f, 1.0f};

    public:
        EditorLayer();

        void onAttach() override;
        void onDetach() override;
        void onUpdate(Timestep timestep) override;
        void onImGuiRender() override;
        void onEvent(Event& event) override;
    };
}
