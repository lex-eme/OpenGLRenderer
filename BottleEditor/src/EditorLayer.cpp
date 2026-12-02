#include "EditorLayer.h"

#include <glm/gtc/type_ptr.inl>
#include <glm/ext/matrix_transform.hpp>
#include <imgui/imgui.h>

#include "Bottleneck/Debug/Instrumentor.h"
#include "Bottleneck/Scene/ScriptableEntity.h"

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

        m_activeScene = CreateRef<Scene>();

        auto square = m_activeScene->createEntity("Green Square");
        square.addComponent<SpriteRendererComponent>(glm::vec4{0.0f, 1.0f, 0.0f, 1.0f});

        m_squareEntity = square;

        m_cameraEntity = m_activeScene->createEntity("Camera Entity");
        m_cameraEntity.addComponent<CameraComponent>();

        m_secondCamera = m_activeScene->createEntity("Clip-Space Entity");
        auto& cc = m_secondCamera.addComponent<CameraComponent>();
        cc.Primary = false;

        class CameraController : public ScriptableEntity {
        public:
            void OnCreate() override {
                auto& transform = getComponent<TransformComponent>().Transform;
                transform[3][0] = rand() % 10 - 5.0f;
            }

            void OnDestroy() override {
            }

            void OnUpdate(const Timestep ts) override {
                auto& transform = getComponent<TransformComponent>().Transform;
                constexpr float speed = 5.0f;

                if (Input::IsKeyPressed(Key::A))
                    transform[3][0] -= speed * ts;
                if (Input::IsKeyPressed(Key::D))
                    transform[3][0] += speed * ts;
                if (Input::IsKeyPressed(Key::W))
                    transform[3][1] += speed * ts;
                if (Input::IsKeyPressed(Key::S))
                    transform[3][1] -= speed * ts;
            }
        };

        m_cameraEntity.addComponent<NativeScriptComponent>().bind<CameraController>();
        m_secondCamera.addComponent<NativeScriptComponent>().bind<CameraController>();

        m_sceneHierarchyPanel.setContext(m_activeScene);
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
        m_framebuffer->bind();
        RenderCommand::SetClearColor({0.1f, 0.1f, 0.1f, 1});
        RenderCommand::Clear();

        Renderer2D::BeginScene(m_cameraController.getCamera());
        m_activeScene->onUpdate(timestep);
        Renderer2D::EndScene();

        m_framebuffer->unbind();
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
            m_activeScene->onViewportResize(static_cast<uint32_t>(m_ViewportSize.x),
                                            static_cast<uint32_t>(m_ViewportSize.y));
        }
        const uint32_t textureID = m_framebuffer->getColorAttachmentRendererID();
        ImGui::Image(textureID, ImVec2{m_ViewportSize.x, m_ViewportSize.y}, ImVec2{0, 1}, ImVec2{1, 0});
        ImGui::End();
        ImGui::PopStyleVar();

        m_sceneHierarchyPanel.onImGuiRender();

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

        if (m_squareEntity) {
            ImGui::Separator();
            const auto& tag = m_squareEntity.getComponent<TagComponent>().Tag;
            ImGui::Text("%s", tag.c_str());

            auto& squareColor = m_squareEntity.getComponent<SpriteRendererComponent>().Color;
            ImGui::ColorEdit4("Square Color", glm::value_ptr(squareColor));
            ImGui::Separator();
        }

        ImGui::DragFloat3("Camera Transform",
                          glm::value_ptr(m_cameraEntity.getComponent<TransformComponent>().Transform[3]));

        if (ImGui::Checkbox("Camera A", &m_primaryCamera)) {
            m_cameraEntity.getComponent<CameraComponent>().Primary = m_primaryCamera;
            m_secondCamera.getComponent<CameraComponent>().Primary = !m_primaryCamera;
        } {
            auto& camera = m_secondCamera.getComponent<CameraComponent>().Camera;
            float orthoSize = camera.getOrthographicSize();
            if (ImGui::DragFloat("Second Camera Ortho Size", &orthoSize))
                camera.setOrthographicSize(orthoSize);
        }
        ImGui::End();
    }

    void EditorLayer::onEvent(Event& event) {
        m_cameraController.onEvent(event);
    }
}
