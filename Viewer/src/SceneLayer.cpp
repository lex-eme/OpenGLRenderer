#include "SceneLayer.h"

#include "Bottleneck/Scene/SceneSerializer.h"


SceneLayer::SceneLayer()
    : Layer("Scene View") {
}

SceneLayer::SceneLayer(const uint32_t width, const uint32_t height)
    : Layer("Scene View") {
    m_viewportSize.x = width;
    m_viewportSize.y = height;
}

void SceneLayer::onAttach() {
    Bottleneck::FramebufferSpecification viewportSpec;
    viewportSpec.Attachments = {
        Bottleneck::FramebufferTextureFormat::RGBA8,
        Bottleneck::FramebufferTextureFormat::Depth
    };

    viewportSpec.Width = m_viewportSize.x;
    viewportSpec.Height = m_viewportSize.y;
    viewportSpec.Samples = 4;

    m_framebuffer = Bottleneck::Framebuffer::Create(viewportSpec);

    Bottleneck::FramebufferSpecification shadowSpec;
    shadowSpec.Attachments = {
        Bottleneck::FramebufferTextureFormat::DEPTH_TEXTURE
    };

    shadowSpec.Width = 1024;
    shadowSpec.Height = 1024;

    m_shadowMapFramebuffer = Bottleneck::Framebuffer::Create(shadowSpec);

    m_activeScene = Bottleneck::CreateRef<Bottleneck::Scene>();

    if (const auto commandLineArgs = Bottleneck::Application::get().GetCommandLineArgs(); commandLineArgs.Count > 1) {
        const auto sceneFilePath = commandLineArgs[1];
        const Bottleneck::SceneSerializer serializer(m_activeScene);
        serializer.deserialize(sceneFilePath);
    }

    m_editorCamera = Bottleneck::EditorCamera(45.0f, 1.778f, 0.1f, 1000.0f);
}

void SceneLayer::onUpdate(const Bottleneck::Timestep timestep) {
    // Resize
    if (const auto& spec = m_framebuffer->getSpecification();
        m_viewportSize.x > 0.0f && m_viewportSize.y > 0.0f && // zero sized framebuffer is invalid
        (spec.Width != m_viewportSize.x || spec.Height != m_viewportSize.y)) {
        m_framebuffer->resize(static_cast<uint32_t>(m_viewportSize.x), static_cast<uint32_t>(m_viewportSize.y));

        m_editorCamera.setViewportSize(m_viewportSize.x, m_viewportSize.y);
        m_activeScene->onViewportResize(static_cast<uint32_t>(m_viewportSize.x),
                                        static_cast<uint32_t>(m_viewportSize.y));
    }

    m_editorCamera.onUpdate(timestep);

    m_activeScene->onUpdateRuntime(timestep, m_editorCamera, m_framebuffer, m_shadowMapFramebuffer);

    m_framebuffer->blitFramebufferInWindowFramebuffer();
}

void SceneLayer::onEvent(Bottleneck::Event& event) {
    m_editorCamera.onEvent(event);

    Bottleneck::EventDispatcher dispatcher(event);
    dispatcher.dispatch<Bottleneck::WindowFramebufferResizeEvent>(BN_BIND_EVENT_FN(SceneLayer::onFramebufferResizeEvent));
}

bool SceneLayer::onFramebufferResizeEvent(const Bottleneck::WindowFramebufferResizeEvent& event) {
    m_viewportSize.x = event.getWidth();
    m_viewportSize.y = event.getHeight();
    return false;
}
