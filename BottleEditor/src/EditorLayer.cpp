#include "EditorLayer.h"

#include <glm/gtc/type_ptr.inl>
#include <imgui/imgui.h>

#include "Bottleneck/Debug/Instrumentor.h"
#include "Bottleneck/Scene/SceneSerializer.h"
#include "Bottleneck/Utils/PlatformUtils.h"
#include "imgui/ImGuizmo.h"

#include "Bottleneck/Math/Math.h"
#include "Bottleneck/Renderer/MeshImporter.h"

namespace Bottleneck {
    extern const std::filesystem::path g_AssetPath;

    static bool IsMeshExtension(const std::filesystem::path& extension) {
        return extension == ".fbx" || extension == ".obj";
    }

    EditorLayer::EditorLayer()
        : Layer("Editor") {
    }

    void EditorLayer::onAttach() {
        BN_PROFILE_FUNCTION();

        FramebufferSpecification viewportSpec;
        viewportSpec.Attachments = {
            FramebufferTextureFormat::RGBA8, // color attachment
            FramebufferTextureFormat::RED_INTEGER, // entity ID attachment
            FramebufferTextureFormat::Depth
        };

        viewportSpec.Width = 720;
        viewportSpec.Height = 720;

        m_framebuffer = Framebuffer::Create(viewportSpec);

        FramebufferSpecification shadowSpec;
        shadowSpec.Attachments = {
            FramebufferTextureFormat::DEPTH_TEXTURE
        };

        shadowSpec.Width = 1024;
        shadowSpec.Height = 1024;

        m_shadowMapFramebuffer = Framebuffer::Create(shadowSpec);

        if (const auto commandLineArgs = Application::get().GetCommandLineArgs(); commandLineArgs.Count > 1) {
            const auto sceneFilePath = commandLineArgs[1];
            openScene(sceneFilePath);
        } else {
            newScene();
        }

        m_editorCamera = EditorCamera(45.0f, 1.778f, 0.1f, 1000.0f);
        m_sceneHierarchyPanel.setContext(m_activeScene);
        m_contentBrowserPanel.setContext(&m_materialPanel);
    }

    void EditorLayer::onDetach() {
        BN_PROFILE_FUNCTION();
    }

    void EditorLayer::onUpdate(const Timestep timestep) {
        BN_PROFILE_FUNCTION();

        // Resize
        if (const FramebufferSpecification spec = m_framebuffer->getSpecification();
            m_viewportSize.x > 0.0f && m_viewportSize.y > 0.0f && // zero sized framebuffer is invalid
            (spec.Width != m_viewportSize.x || spec.Height != m_viewportSize.y)) {
            m_framebuffer->resize(static_cast<uint32_t>(m_viewportSize.x), static_cast<uint32_t>(m_viewportSize.y));

            m_editorCamera.setViewportSize(m_viewportSize.x, m_viewportSize.y);
            m_activeScene->onViewportResize(static_cast<uint32_t>(m_viewportSize.x),
                                            static_cast<uint32_t>(m_viewportSize.y));
        }

        if (m_viewportHovered) {
            m_editorCamera.onUpdate(timestep);
        }

        if (!m_mustRender) {
            return;
        }

        // Render
        Renderer::ResetStats();
        m_activeScene->onUpdateEditor(timestep, m_editorCamera, m_framebuffer, m_shadowMapFramebuffer);

        auto [mx, my] = ImGui::GetMousePos();
        mx -= m_viewportBounds[0].x;
        my -= m_viewportBounds[0].y;
        const glm::vec2 viewportSize = m_viewportBounds[1] - m_viewportBounds[0];
        my = viewportSize.y - my;
        const int mouseX = static_cast<int>(mx);
        const int mouseY = static_cast<int>(my);

        if (mouseX >= 0 && mouseY >= 0 && mouseX < static_cast<int>(viewportSize.x) && mouseY < static_cast<int>(
                viewportSize.y)) {
            int pixelData = m_framebuffer->readPixel(1, mouseX, mouseY);
            m_hoveredEntity = pixelData == -1
                                  ? Entity()
                                  : Entity(static_cast<entt::entity>(pixelData), m_activeScene.get());
        }

        m_framebuffer->unbind();
    }

    void EditorLayer::onImGuiRender() {
        BN_PROFILE_FUNCTION();

        ImGuiStyle& style = ImGui::GetStyle();
        const float minWinSizeX = style.WindowMinSize.x;
        style.WindowMinSize.x = 300.0f;
        ImGui::DockSpaceOverViewport();
        style.WindowMinSize.x = minWinSizeX;

        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2{0, 0});
        ImGui::Begin("Viewport");
        auto viewportMinRegion = ImGui::GetWindowContentRegionMin();
        auto viewportMaxRegion = ImGui::GetWindowContentRegionMax();
        auto viewportOffset = ImGui::GetWindowPos();
        m_viewportBounds[0] = {viewportMinRegion.x + viewportOffset.x, viewportMinRegion.y + viewportOffset.y};
        m_viewportBounds[1] = {viewportMaxRegion.x + viewportOffset.x, viewportMaxRegion.y + viewportOffset.y};

        m_viewportFocused = ImGui::IsWindowFocused();
        m_viewportHovered = ImGui::IsWindowHovered();
        Application::get().getImGuiLayer()->blockEvents(!m_viewportHovered);

        ImVec2 viewportPanelSize = ImGui::GetContentRegionAvail();
        m_viewportSize = {viewportPanelSize.x, viewportPanelSize.y};

        const uint32_t textureID = m_framebuffer->getColorAttachmentRendererID();
        ImGui::Image(textureID, ImVec2{m_viewportSize.x, m_viewportSize.y}, ImVec2{0, 1}, ImVec2{1, 0});

        if (ImGui::BeginDragDropTarget()) {
            if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("CONTENT_BROWSER_ITEM")) {
                const std::filesystem::path::value_type* pathString = static_cast<std::filesystem::path::value_type*>(
                    payload->Data);
                std::filesystem::path relPath = std::filesystem::path(pathString);
                const std::filesystem::path path = std::filesystem::path(g_AssetPath) / relPath;

                if (IsMeshExtension(path.extension())) {
                    Entity entity = m_activeScene->createEntity(path.stem().string());
                    auto mesh = MeshLibrary::Load(path);
                    entity.addComponent<MeshRendererComponent>(mesh);
                    m_sceneHierarchyPanel.setSelectedEntity(entity);
                } else if (path.extension() == ".mat") {
                    if (m_hoveredEntity && m_hoveredEntity.hasComponent<MeshRendererComponent>()) {
                        auto& component = m_hoveredEntity.getComponent<MeshRendererComponent>();
                        component.Materials[0] = MaterialLibrary::Load(path);
                    }
                } else {
                    openScene(path);
                }
            }
            ImGui::EndDragDropTarget();
        }

        // Gizmos
        Entity selectedEntity = m_sceneHierarchyPanel.getSelectedEntity();
        if (selectedEntity && m_gizmoType != -1) {
            ImGuizmo::SetOrthographic(false);
            ImGuizmo::SetDrawlist();

            ImGuizmo::SetRect(m_viewportBounds[0].x, m_viewportBounds[0].y,
                              m_viewportBounds[1].x - m_viewportBounds[0].x,
                              m_viewportBounds[1].y - m_viewportBounds[0].y);

            // Editor camera
            const glm::mat4& cameraProjection = m_editorCamera.getProjection();
            glm::mat4 cameraView = m_editorCamera.getViewMatrix();

            // Entity transform
            auto& tc = selectedEntity.getComponent<TransformComponent>();
            glm::mat4 transform = tc.getTransform();

            // Snapping
            const bool snap = Input::IsKeyPressed(Key::LeftControl);
            float snapValue = 0.5f; // Snap to 0.5m for translation/scale
            // Snap to 45 degrees for rotation
            if (m_gizmoType == ImGuizmo::OPERATION::ROTATE) {
                snapValue = 45.0f;
            }

            const float snapValues[3] = {snapValue, snapValue, snapValue};

            ImGuizmo::Manipulate(glm::value_ptr(cameraView), glm::value_ptr(cameraProjection),
                                 static_cast<ImGuizmo::OPERATION>(m_gizmoType),
                                 m_gizmoLocal ? ImGuizmo::LOCAL : ImGuizmo::WORLD, glm::value_ptr(transform), nullptr,
                                 snap ? snapValues : nullptr);

            if (ImGuizmo::IsUsing()) {
                glm::vec3 translation, rotation, scale;
                Math::DecomposeTransform(transform, translation, rotation, scale);

                const glm::vec3 deltaRotation = rotation - tc.Rotation;
                tc.Translation = translation;
                tc.Rotation += deltaRotation;
                tc.Scale = scale;
            }
        }

        ImGui::End();
        ImGui::PopStyleVar();

        m_sceneHierarchyPanel.onImGuiRender();
        m_contentBrowserPanel.onImGuiRender();
        m_materialPanel.onImGuiRender();

        ImGui::Begin("Stats", nullptr, ImGuiWindowFlags_MenuBar);
        if (ImGui::BeginMenuBar()) {
            if (ImGui::BeginMenu("File")) {
                if (ImGui::MenuItem("New", "Ctrl+N")) {
                    newScene();
                }

                if (ImGui::MenuItem("Open...", "Ctrl+O")) {
                    openScene();
                }

                if (ImGui::MenuItem("Save", "Ctrl+S")) {
                    SaveScene();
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

        std::string name = "None";
        if (m_hoveredEntity) {
            name = m_hoveredEntity.getComponent<TagComponent>().Tag;
        }

        ImGui::Text("Hovered Entity: %s", name.c_str());

        const auto stats = Renderer::GetStats();
        auto io = ImGui::GetIO();
        ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);
        ImGui::Text("Renderer Stats:");
        ImGui::Text("Draw Calls: %d", stats.DrawCalls);
        ImGui::Text("Vertices: %d", stats.GetTotalIndexCount());
        ImGui::Text("Triangles: %d", stats.GetTotalTriCount());

        ImGui::End();
    }

    void EditorLayer::onEvent(Event& event) {
        m_editorCamera.onEvent(event);

        EventDispatcher dispatcher(event);
        dispatcher.dispatch<KeyPressedEvent>(BN_BIND_EVENT_FN(EditorLayer::onKeyPressed));
        dispatcher.dispatch<MouseButtonPressedEvent>(BN_BIND_EVENT_FN(EditorLayer::onMouseButtonPressed));
        dispatcher.dispatch<WindowFocusEvent>(BN_BIND_EVENT_FN(EditorLayer::onWindowFocus));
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
                if (control) {
                    if (shift) {
                        saveSceneAs();
                    } else {
                        SaveScene();
                    }
                }

                break;
            }

            // Gizmos
            case Key::Q:
                BN_TRACE("Deactivate gizmo");
                m_gizmoType = -1;
                break;
            case Key::W:
                BN_TRACE("Activate gizmo type Translation");
                m_gizmoType = ImGuizmo::OPERATION::TRANSLATE;
                break;
            case Key::E:
                BN_TRACE("Activate gizmo type Rotation");
                m_gizmoType = ImGuizmo::OPERATION::ROTATE;
                break;
            case Key::R:
                BN_TRACE("Activate gizmo type Scale");
                m_gizmoType = ImGuizmo::OPERATION::SCALE;
                break;
            case Key::Tab:
                BN_TRACE("Gizmo switched to {0}", m_gizmoLocal ? "LOCAL" : "WORLD");
                m_gizmoLocal = !m_gizmoLocal;
                break;
            case Key::F: {
                if (auto selection = m_sceneHierarchyPanel.getSelectedEntity()) {
                    BN_TRACE("Camera set focal point to {0}", selection.getComponent<TagComponent>().Tag);
                    m_editorCamera.setFocusPoint(selection.getComponent<TransformComponent>().Translation);
                }
                break;
            }
            default: break;
        }

        return false;
    }

    bool EditorLayer::onMouseButtonPressed(const MouseButtonPressedEvent& event) {
        if (event.GetMouseButton() == Mouse::ButtonLeft) {
            if (m_viewportHovered && !ImGuizmo::IsOver() && !Input::IsKeyPressed(Key::LeftAlt))
                m_sceneHierarchyPanel.setSelectedEntity(m_hoveredEntity);
        }

        return false;
    }

    bool EditorLayer::onWindowFocus(const WindowFocusEvent& event) {
        m_mustRender = event.hasFocus();
        BN_CORE_INFO("Must render {0}", m_mustRender);
        return false;
    }

    void EditorLayer::newScene() {
        BN_TRACE("New scene");
        m_activeScene = CreateRef<Scene>();
        m_activeScene->onViewportResize(static_cast<uint32_t>(m_viewportSize.x),
                                        static_cast<uint32_t>(m_viewportSize.y));
        m_sceneHierarchyPanel.setContext(m_activeScene);

        m_editorScenePath = std::filesystem::path();

        auto entity = m_activeScene->createEntity("Directional Light");
        entity.addComponent<DirectionalLightComponent>();
        auto& transform = entity.getComponent<TransformComponent>();
        transform.Rotation.x = glm::radians(-45.0f);
    }

    void EditorLayer::openScene() {
        BN_TRACE("Open scene");
        const std::filesystem::path filepath = FileDialogs::OpenFile("Bottle Scene (*.bottle)\0*.bottle\0");
        if (!filepath.empty()) {
            openScene(filepath);
        }
    }

    void EditorLayer::openScene(const std::filesystem::path& path) {
        if (path.extension().string() != ".bottle") {
            BN_WARN("Could not load {0} - not a scene file", path.filename().string());
            return;
        }

        const Ref<Scene> newScene = CreateRef<Scene>();
        if (SceneSerializer serializer(newScene); serializer.deserialize(path.string())) {
            m_activeScene = newScene;
            m_activeScene->onViewportResize(static_cast<uint32_t>(m_viewportSize.x),
                                            static_cast<uint32_t>(m_viewportSize.y));
            m_sceneHierarchyPanel.setContext(m_activeScene);

            m_editorScenePath = path;
        }

        m_hoveredEntity = Entity();
    }

    void EditorLayer::SaveScene() {
        BN_TRACE("Save scene");
        if (!m_editorScenePath.empty()) {
            serializeScene(m_activeScene, m_editorScenePath);
        } else {
            saveSceneAs();
        }
    }

    void EditorLayer::saveSceneAs() {
        BN_TRACE("Save scene as");
        auto filepath = FileDialogs::SaveFile("Bottle Scene (*.bottle)\0*.bottle\0");
        if (!filepath.empty()) {
            filepath.replace_extension(".bottle");
            serializeScene(m_activeScene, filepath);
            m_editorScenePath = filepath;
        }
    }

    void EditorLayer::serializeScene(const Ref<Scene>& scene, const std::filesystem::path& path) {
        const SceneSerializer serializer(scene);
        serializer.serialize(path.string());
    }
}
