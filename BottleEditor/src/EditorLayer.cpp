#include "EditorLayer.h"

#include <glm/gtc/type_ptr.inl>
#include <glm/ext/matrix_transform.hpp>
#include "../../dependencies/imgui/imgui.h"
#include "Bottleneck/Debug/Instrumentor.h"

namespace Bottleneck {
    EditorLayer::EditorLayer()
        : Layer("Sandbox 2D"), m_cameraController(1.0f) {
    }

    void EditorLayer::onAttach() {
        BN_PROFILE_FUNCTION();

        m_texture = Texture2D::Create("assets/textures/vince.png");

        FramebufferSpecification viewportSpec;
        viewportSpec.Width = 720;
        viewportSpec.Height = 720;
        m_framebuffer = Framebuffer::Create(viewportSpec);
    }

    void EditorLayer::onDetach() {
        BN_PROFILE_FUNCTION();
    }

    void EditorLayer::onUpdate(const Timestep timestep) {
        BN_PROFILE_FUNCTION();

        // Update
        if (m_ViewportFocused) {
            m_cameraController.onUpdate(timestep);
        }

        Renderer2D::ResetStats();

        // Render
        {
            BN_PROFILE_SCOPE("Renderer Prep");
            m_framebuffer->bind();
            RenderCommand::SetClearColor({0.1f, 0.1f, 0.1f, 1});
            RenderCommand::Clear();
        }

        static float rotation = 0.0f;
        rotation += timestep * 50.0f; {
            BN_PROFILE_SCOPE("Renderer Draw");
            Renderer2D::BeginScene(m_cameraController.getCamera());
            Renderer2D::DrawRotatedQuad({1.0f, 0.0f}, {0.8f, 0.8f}, -45.0f, m_color);
            Renderer2D::DrawQuad({-1.0f, 0.0f}, {0.8f, 0.8f}, {0.8f, 0.2f, 0.3f, 1.0f});
            Renderer2D::DrawQuad({0.5f, -0.5f}, {0.5f, 0.75f}, {0.2f, 0.3f, 0.8f, 1.0f});
            Renderer2D::DrawQuad({0.0f, 0.0f, -0.1f}, {20.0f, 20.0f}, m_texture, 10.0f);
            Renderer2D::DrawRotatedQuad({-2.0f, 0.0f, 0.0f}, {1.0f, 1.0f}, rotation, m_texture, 20.0f);
            Renderer2D::EndScene();

            Renderer2D::BeginScene(m_cameraController.getCamera());
            for (float y = -5.0f; y < 5.0f; y += 0.5f) {
                for (float x = -5.0f; x < 5.0f; x += 0.5f) {
                    glm::vec4 color = {(x + 5.0f) / 10.0f, 0.4f, (y + 5.0f) / 10.0f, 0.7f};
                    Renderer2D::DrawQuad({x, y}, {0.45f, 0.45f}, color);
                }
            }
            Renderer2D::EndScene();
            m_framebuffer->unbind();
        }
    }

    void EditorLayer::onImGuiRender() {
        BN_PROFILE_FUNCTION();
        ImGui::DockSpaceOverViewport();

        ImGui::ShowDemoWindow();

        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2{0, 0});
        ImGui::Begin("Viewport");

        m_ViewportFocused = ImGui::IsWindowFocused();
        m_ViewportHovered = ImGui::IsWindowHovered();
        Application::get().getImGuiLayer()->blockEvents(!m_ViewportFocused || !m_ViewportHovered);

        ImVec2 viewportPanelSize = ImGui::GetContentRegionAvail();
        if (m_ViewportSize != *reinterpret_cast<glm::vec2*>(&viewportPanelSize)) {
            m_framebuffer->resize(static_cast<uint32_t>(viewportPanelSize.x),
                                  static_cast<uint32_t>(viewportPanelSize.y));
            m_ViewportSize = {viewportPanelSize.x, viewportPanelSize.y};

            m_cameraController.onResize(viewportPanelSize.x, viewportPanelSize.y);
        }
        const uint32_t textureID = m_framebuffer->getColorAttachmentRendererID();
        ImGui::Image(textureID, ImVec2{m_ViewportSize.x, m_ViewportSize.y}, ImVec2{0, 1}, ImVec2{1, 0});
        ImGui::End();
        ImGui::PopStyleVar();

        ImGui::Begin("Settings", nullptr, ImGuiWindowFlags_MenuBar);
        if (ImGui::BeginMenuBar()) {
            if (ImGui::BeginMenu("File")) {
                if (ImGui::MenuItem("Exit")) Application::get().close();
                ImGui::EndMenu();
            }

            ImGui::EndMenuBar();
        }
        auto stats = Renderer2D::GetStats();
        ImGui::Text("Renderer2D Stats:");
        ImGui::Text("Draw Calls: %d", stats.DrawCalls);
        ImGui::Text("Quads: %d", stats.QuadCount);
        ImGui::Text("Vertices: %d", stats.GetTotalVertexCount());
        ImGui::Text("Indices: %d", stats.GetTotalIndexCount());

        ImGui::ColorEdit4("Color", glm::value_ptr(m_color));
        ImGui::End();
    }

    void EditorLayer::onEvent(Event& event) {
        m_cameraController.onEvent(event);
    }
}
