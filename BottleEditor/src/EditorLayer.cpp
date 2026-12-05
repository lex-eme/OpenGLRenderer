#include "EditorLayer.h"

#include <glm/gtc/type_ptr.inl>
#include <imgui/imgui.h>

#include "Bottleneck/Debug/Instrumentor.h"
#include "Bottleneck/Scene/ScriptableEntity.h"
#include "Bottleneck/Scene/SceneSerializer.h"
#include "Bottleneck/Utils/PlatformUtils.h"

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

#if 0
        auto square = m_activeScene->createEntity("Green Square");
        square.addComponent<SpriteRendererComponent>(glm::vec4{0.0f, 1.0f, 0.0f, 1.0f});

        auto redSquare = m_activeScene->createEntity("Red Square");
        redSquare.addComponent<SpriteRendererComponent>(glm::vec4{1.0f, 0.0f, 0.0f, 1.0f});

        m_firstCamera = m_activeScene->createEntity("Camera A");
        m_firstCamera.addComponent<CameraComponent>();

        class CameraController : public ScriptableEntity {
        public:
            void OnCreate() override {
            }

            void OnDestroy() override {
            }

            void OnUpdate(const Timestep timestep) override {
                auto& translation = getComponent<TransformComponent>().Translation;
                constexpr float speed = 5.0f;

                if (Input::IsKeyPressed(Key::A))
                    translation.x -= speed * timestep;
                if (Input::IsKeyPressed(Key::D))
                    translation.x += speed * timestep;
                if (Input::IsKeyPressed(Key::W))
                    translation.y += speed * timestep;
                if (Input::IsKeyPressed(Key::S))
                    translation.y -= speed * timestep;
            }
        };

        m_firstCamera.addComponent<NativeScriptComponent>().bind<CameraController>();
#endif

        m_sceneHierarchyPanel.setContext(m_activeScene);
    }

    void EditorLayer::onDetach() {
        BN_PROFILE_FUNCTION();
    }

    void EditorLayer::onUpdate(const Timestep timestep) {
        BN_PROFILE_FUNCTION();

        // Update
        if (m_viewportFocused) {
            m_cameraController.onUpdate(timestep);
        }

        Renderer2D::ResetStats();
        m_framebuffer->bind();
        RenderCommand::SetClearColor({0.1f, 0.1f, 0.1f, 1});
        RenderCommand::Clear();

        //Renderer2D::BeginScene(m_cameraController.getCamera());
        m_activeScene->onUpdate(timestep);
        //Renderer2D::EndScene();

        m_framebuffer->unbind();
    }

    void EditorLayer::onImGuiRender() {
        BN_PROFILE_FUNCTION();

        ImGuiStyle& style = ImGui::GetStyle();
        const float minWinSizeX = style.WindowMinSize.x;
        style.WindowMinSize.x = 370.0f;
        ImGui::DockSpaceOverViewport();
        style.WindowMinSize.x = minWinSizeX;

        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2{0, 0});
        ImGui::Begin("Viewport");

        m_viewportFocused = ImGui::IsWindowFocused();
        m_viewportHovered = ImGui::IsWindowHovered();
        Application::get().getImGuiLayer()->blockEvents(!m_viewportFocused || !m_viewportHovered);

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

        ImGui::Begin("Stats", nullptr, ImGuiWindowFlags_MenuBar);
        if (ImGui::BeginMenuBar()) {
            if (ImGui::BeginMenu("File")) {
                if (ImGui::MenuItem("New", "Ctrl+N")) {
                    newScene();
                }

                if (ImGui::MenuItem("Open...", "Ctrl+O")) {
                    openScene();
                }

                if (ImGui::MenuItem("Save As...", "Ctrl+Shift+S")) {
                    saveSceneAs();
                }

                if (ImGui::MenuItem("Exit")) {
                    Application::get().close();
                }
                ImGui::EndMenu();
            }

            ImGui::EndMenuBar();
        }
        const auto stats = Renderer2D::GetStats();
        ImGui::Text("Renderer2D Stats:");
        ImGui::Text("Draw Calls: %d", stats.DrawCalls);
        ImGui::Text("Quads: %d", stats.QuadCount);
        ImGui::Text("Vertices: %d", stats.GetTotalVertexCount());
        ImGui::Text("Indices: %d", stats.GetTotalIndexCount());

        ImGui::End();
    }

    void EditorLayer::onEvent(Event& event) {
        m_cameraController.onEvent(event);

        EventDispatcher dispatcher(event);
        dispatcher.dispatch<KeyPressedEvent>(BN_BIND_EVENT_FN(EditorLayer::onKeyPressed));
    }

    bool EditorLayer::onKeyPressed(const KeyPressedEvent& event) {
        const bool control = Input::IsKeyPressed(Key::LeftControl) || Input::IsKeyPressed(Key::RightControl);
        const bool shift = Input::IsKeyPressed(Key::LeftShift) || Input::IsKeyPressed(Key::RightShift);
        switch (event.getKeyCode()) {
            case Key::N: {
                if (control)
                    newScene();
                break;
            }
            case Key::O: {
                if (control)
                    openScene();
                break;
            }
            case Key::S: {
                if (control && shift)
                    saveSceneAs();
                break;
            }
            default: break;
        }
    }

    void EditorLayer::newScene() {
        m_activeScene = CreateRef<Scene>();
        m_activeScene->onViewportResize(static_cast<uint32_t>(m_ViewportSize.x),
                                        static_cast<uint32_t>(m_ViewportSize.y));
        m_sceneHierarchyPanel.setContext(m_activeScene);
    }

    void EditorLayer::openScene() {
        //std::string filepath = FileDialogs::OpenFile("Bottle Scene (*.bottle)\0*.bottle\0");
        const std::string filepath = FileDialogs::OpenFile(nullptr);
        if (!filepath.empty()) {
            m_activeScene = CreateRef<Scene>();
            m_activeScene->onViewportResize(static_cast<uint32_t>(m_ViewportSize.x),
                                            static_cast<uint32_t>(m_ViewportSize.y));
            m_sceneHierarchyPanel.setContext(m_activeScene);

            SceneSerializer serializer(m_activeScene);
            serializer.Deserialize(filepath);
        }
    }

    void EditorLayer::saveSceneAs() const {
        //const std::string filepath = FileDialogs::SaveFile("Bottle Scene (*.bottle)\0*.bottle\0");
        const std::string filepath = FileDialogs::SaveFile(nullptr);
        if (!filepath.empty()) {
            SceneSerializer serializer(m_activeScene);
            serializer.Serialize(filepath);
        }
    }
}
