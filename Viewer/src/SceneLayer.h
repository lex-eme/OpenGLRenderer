#pragma once

#include "Bottleneck.h"

class SceneLayer final : public Bottleneck::Layer {
    Bottleneck::EditorCamera m_editorCamera;
    std::filesystem::path m_editorScenePath;

    Bottleneck::Ref<Bottleneck::Framebuffer> m_framebuffer;
    Bottleneck::Ref<Bottleneck::Framebuffer> m_shadowMapFramebuffer;

    Bottleneck::Ref<Bottleneck::Scene> m_activeScene;
    glm::vec2 m_viewportSize = {0.0f, 0.0f};

public:
    SceneLayer();
    SceneLayer(uint32_t width, uint32_t height);

    void onAttach() override;
    void onUpdate(Bottleneck::Timestep timestep) override;
    void onEvent(Bottleneck::Event& event) override;

private:
    bool onFramebufferResizeEvent(const Bottleneck::WindowFramebufferResizeEvent& event);
};
