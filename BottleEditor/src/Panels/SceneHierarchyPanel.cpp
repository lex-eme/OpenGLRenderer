#include "SceneHierarchyPanel.h"

#include <imgui/imgui.h>
#include <imgui/imgui_stdlib.h>
#include <glm/gtc/type_ptr.hpp>

#include "Bottleneck/Debug/Instrumentor.h"
#include "Bottleneck/Renderer/MaterialSerializer.h"
#include "Bottleneck/Renderer/MeshImporter.h"
#include "imgui/imgui_internal.h"


namespace Bottleneck {
    extern const std::filesystem::path g_AssetPath;

    SceneHierarchyPanel::SceneHierarchyPanel(const Ref<Scene>& context) {
        setContext(context);
    }

    void SceneHierarchyPanel::setContext(const Ref<Scene>& context) {
        m_context = context;
        m_selectionContext = {};
    }

    void SceneHierarchyPanel::onImGuiRender() {
        BN_PROFILE_FUNCTION();

        ImGui::Begin("Scene Hierarchy");

        m_context->m_registry.view<entt::entity>().each([&](auto entityID) {
            const Entity entity{entityID, m_context.get()};
            drawEntityNode(entity);
        });

        if (ImGui::IsMouseDown(0) && ImGui::IsWindowHovered())
            m_selectionContext = {};

        // Right-click on blank space
        const ImGuiPopupFlags flags = ImGuiPopupFlags_MouseButtonRight | ImGuiPopupFlags_NoOpenOverItems;
        if (ImGui::BeginPopupContextWindow(nullptr, flags)) {
            if (ImGui::MenuItem("Create Empty Entity")) {
                const auto entity = m_context->createEntity("Empty Entity");
                setSelectedEntity(entity);
            }

            if (ImGui::MenuItem("Create Directional Light")) {
                auto entity = m_context->createEntity("Directional Light");
                entity.addComponent<DirectionalLightComponent>();
                setSelectedEntity(entity);
            }

            ImGui::EndPopup();
        }

        ImGui::End();

        ImGui::Begin("Properties");
        if (m_selectionContext) {
            drawComponents(m_selectionContext);
        }

        ImGui::End();
    }

    void SceneHierarchyPanel::drawEntityNode(Entity entity) {
        BN_PROFILE_FUNCTION();

        const auto& tag = entity.getComponent<TagComponent>().Tag;

        ImGuiTreeNodeFlags flags = m_selectionContext == entity ? ImGuiTreeNodeFlags_Selected : 0;
        flags |= ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_SpanAvailWidth;

        const bool opened = ImGui::TreeNodeEx(
            reinterpret_cast<void*>(static_cast<uint64_t>(static_cast<uint32_t>(entity))), flags, tag.c_str());
        if (ImGui::IsItemClicked()) {
            m_selectionContext = entity;
        }

        bool entityDeleted = false;
        if (ImGui::BeginPopupContextItem()) {
            if (ImGui::MenuItem("Delete Entity"))
                entityDeleted = true;

            ImGui::EndPopup();
        }

        if (opened) {
            ImGui::TreePop();
        }

        if (entityDeleted) {
            m_context->destroyEntity(entity);
            if (m_selectionContext == entity)
                m_selectionContext = {};
        }
    }

    static void DrawVec3Control(const std::string& label, glm::vec3& values, const float resetValue = 0.0f,
                                const float columnWidth = 100.0f) {
        const ImGuiIO& io = ImGui::GetIO();
        auto boldFont = io.Fonts->Fonts[0];

        ImGui::PushID(label.c_str());

        ImGui::Columns(2);
        ImGui::SetColumnWidth(0, columnWidth);
        ImGui::Text(label.c_str());
        ImGui::NextColumn();

        ImGui::PushMultiItemsWidths(3, ImGui::CalcItemWidth());
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2{0, 0});

        const float lineHeight = ImGui::GetFontBaked()->Size + GImGui->Style.FramePadding.y * 2.0f;
        const ImVec2 buttonSize = {lineHeight + 3.0f, lineHeight};

        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4{0.8f, 0.1f, 0.15f, 1.0f});
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4{0.9f, 0.2f, 0.2f, 1.0f});
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4{0.8f, 0.1f, 0.15f, 1.0f});
        ImGui::PushFont(boldFont);
        if (ImGui::Button("X", buttonSize)) {
            values.x = resetValue;
        }
        ImGui::PopStyleColor(3);
        ImGui::PopFont();

        ImGui::SameLine();
        ImGui::DragFloat("##X", &values.x, 0.1f, 0.0f, 0.0f, "%.2f");
        ImGui::PopItemWidth();
        ImGui::SameLine();

        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4{0.2f, 0.7f, 0.2f, 1.0f});
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4{0.3f, 0.8f, 0.3f, 1.0f});
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4{0.2f, 0.7f, 0.2f, 1.0f});
        ImGui::PushFont(boldFont);
        if (ImGui::Button("Y", buttonSize)) {
            values.y = resetValue;
        }
        ImGui::PopStyleColor(3);
        ImGui::PopFont();

        ImGui::SameLine();
        ImGui::DragFloat("##Y", &values.y, 0.1f, 0.0f, 0.0f, "%.2f");
        ImGui::PopItemWidth();
        ImGui::SameLine();

        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4{0.1f, 0.25f, 0.8f, 1.0f});
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4{0.2f, 0.35f, 0.9f, 1.0f});
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4{0.1f, 0.25f, 0.8f, 1.0f});
        ImGui::PushFont(boldFont);
        if (ImGui::Button("Z", buttonSize)) {
            values.z = resetValue;
        }
        ImGui::PopStyleColor(3);
        ImGui::PopFont();

        ImGui::SameLine();
        ImGui::DragFloat("##Z", &values.z, 0.1f, 0.0f, 0.0f, "%.2f");
        ImGui::PopItemWidth();

        ImGui::PopStyleVar();

        ImGui::Columns(1);

        ImGui::PopID();
    }

    template<typename T, typename UIFunction>
    static void DrawComponent(const std::string& name, Entity entity, UIFunction uiFunction) {
        const ImGuiTreeNodeFlags treeNodeFlags =
                ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_Framed | ImGuiTreeNodeFlags_SpanAvailWidth |
                ImGuiTreeNodeFlags_AllowOverlap | ImGuiTreeNodeFlags_FramePadding;
        if (entity.hasComponent<T>()) {
            auto& component = entity.getComponent<T>();
            const ImVec2 contentRegionAvailable = ImGui::GetContentRegionAvail();

            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2{4, 4});
            const float lineHeight = ImGui::GetFontBaked()->Size + GImGui->Style.FramePadding.y * 2.0f;
            ImGui::Separator();
            const bool open = ImGui::TreeNodeEx(reinterpret_cast<void*>(typeid(T).hash_code()), treeNodeFlags,
                                                name.c_str());
            ImGui::PopStyleVar();
            ImGui::SameLine(contentRegionAvailable.x - lineHeight * 0.5f);
            if (ImGui::Button("+", ImVec2{lineHeight, lineHeight})) {
                ImGui::OpenPopup("ComponentSettings");
            }

            bool removeComponent = false;
            if (ImGui::BeginPopup("ComponentSettings")) {
                if (ImGui::MenuItem("Remove component"))
                    removeComponent = true;

                ImGui::EndPopup();
            }

            if (open) {
                uiFunction(component);
                ImGui::TreePop();
            }

            if (removeComponent) {
                entity.removeComponent<T>();
            }
        }
    }

    void SceneHierarchyPanel::drawComponents(Entity entity) {
        BN_PROFILE_FUNCTION();

        if (entity.hasComponent<TagComponent>()) {
            auto& tag = entity.getComponent<TagComponent>().Tag;
            ImGui::InputText("##Tag", &tag);
        }

        ImGui::SameLine();
        ImGui::PushItemWidth(-1);

        if (ImGui::Button("Add Component"))
            ImGui::OpenPopup("AddComponent");

        if (ImGui::BeginPopup("AddComponent")) {
            displayAddComponentEntry<CameraComponent>("Camera");
            displayAddComponentEntry<SpriteRendererComponent>("Sprite Renderer");
            displayAddComponentEntry<MeshRendererComponent>("Mesh Renderer");

            ImGui::EndPopup();
        }

        ImGui::PopItemWidth();

        DrawComponent<TransformComponent>("Transform", entity, [](auto& component) {
            DrawVec3Control("Translation", component.Translation);
            glm::vec3 rotation = glm::degrees(component.Rotation);
            DrawVec3Control("Rotation", rotation);
            component.Rotation = glm::radians(rotation);
            DrawVec3Control("Scale", component.Scale, 1.0f);
        });

        DrawComponent<CameraComponent>("Camera", entity, [](auto& component) {
            auto& camera = component.Camera;

            ImGui::Checkbox("Primary", &component.Primary);

            const char* projectionTypeStrings[] = {"Perspective", "Orthographic"};
            const char* currentProjectionTypeString = projectionTypeStrings[static_cast<int>(camera.
                getProjectionType())];
            if (ImGui::BeginCombo("Projection", currentProjectionTypeString)) {
                for (int i = 0; i < 2; i++) {
                    const bool isSelected = currentProjectionTypeString == projectionTypeStrings[i];
                    if (ImGui::Selectable(projectionTypeStrings[i], isSelected)) {
                        currentProjectionTypeString = projectionTypeStrings[i];
                        camera.setProjectionType(static_cast<SceneCamera::ProjectionType>(i));
                    }

                    if (isSelected)
                        ImGui::SetItemDefaultFocus();
                }

                ImGui::EndCombo();
            }

            if (camera.getProjectionType() == SceneCamera::ProjectionType::Perspective) {
                float perspectiveVerticalFov = glm::degrees(camera.getPerspectiveVerticalFOV());
                if (ImGui::DragFloat("Vertical FOV", &perspectiveVerticalFov))
                    camera.setPerspectiveVerticalFOV(glm::radians(perspectiveVerticalFov));

                float perspectiveNear = camera.getPerspectiveNearClip();
                if (ImGui::DragFloat("Near", &perspectiveNear))
                    camera.setPerspectiveNearClip(perspectiveNear);

                float perspectiveFar = camera.getPerspectiveFarClip();
                if (ImGui::DragFloat("Far", &perspectiveFar))
                    camera.setPerspectiveFarClip(perspectiveFar);
            }

            if (camera.getProjectionType() == SceneCamera::ProjectionType::Orthographic) {
                float orthoSize = camera.getOrthographicSize();
                if (ImGui::DragFloat("Size", &orthoSize))
                    camera.setOrthographicSize(orthoSize);

                float orthoNear = camera.getOrthographicNearClip();
                if (ImGui::DragFloat("Near", &orthoNear))
                    camera.setOrthographicNearClip(orthoNear);

                float orthoFar = camera.getOrthographicFarClip();
                if (ImGui::DragFloat("Far", &orthoFar))
                    camera.setOrthographicFarClip(orthoFar);

                ImGui::Checkbox("Fixed Aspect Ratio", &component.FixedAspectRatio);
            }
        });

        DrawComponent<SpriteRendererComponent>("Sprite Renderer", entity, [](auto& component) {
            ImGui::ColorEdit4("Color", glm::value_ptr(component.Color));

            ImGui::Button("Texture", ImVec2(100.0f, 0.0f));
            if (ImGui::BeginDragDropTarget()) {
                if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("CONTENT_BROWSER_ITEM")) {
                    const std::filesystem::path::value_type* path = static_cast<std::filesystem::path::value_type*>(
                        payload->Data);
                    std::filesystem::path relPath = std::filesystem::path(path);
                    const std::filesystem::path texturePath = std::filesystem::path(g_AssetPath) / relPath;

                    Ref<Texture2D> texture = TextureLibrary::Load(texturePath.string());

                    if (texture->isLoaded()) {
                        component.Texture = texture;
                    } else {
                        BN_CORE_WARN("Could not load texture: '{0}'", texturePath.filename().string());
                    }
                }
                ImGui::EndDragDropTarget();
            }


            ImGui::DragFloat("Tiling Factor", &component.TilingFactor, 0.1f, 0.0f, 100.0f);
        });

        DrawComponent<MeshRendererComponent>("Mesh Renderer", entity, [](auto& component) {
            ImGui::Button("Mesh", ImVec2(100.0f, 0.0f));
            if (ImGui::BeginDragDropTarget()) {
                if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("CONTENT_BROWSER_ITEM")) {
                    const std::filesystem::path::value_type* path = static_cast<std::filesystem::path::value_type*>(
                        payload->Data);
                    std::filesystem::path relPath = std::filesystem::path(path);
                    const std::filesystem::path texturePath = std::filesystem::path(g_AssetPath) / relPath;
                    component.Mesh = MeshImporter::Import(texturePath.string());
                }
                ImGui::EndDragDropTarget();
            }

            int matIndex = 0;
            for (auto& mat: component.Materials) {
                ImGui::PushID(matIndex);
                ImGui::Button(component.Mesh->getMaterialNames()[matIndex].c_str(), ImVec2(100.0f, 0.0f));
                if (ImGui::BeginDragDropTarget()) {
                    if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("CONTENT_BROWSER_ITEM")) {
                        const std::filesystem::path::value_type* path = static_cast<std::filesystem::path::value_type*>(
                            payload->Data);
                        auto relPath = std::filesystem::path(path);
                        const std::filesystem::path materialPath = std::filesystem::path(g_AssetPath) / relPath;

                        auto material = MaterialLibrary::Load(materialPath);

                        if (material) {
                            mat = material;
                        }
                    }
                    ImGui::EndDragDropTarget();
                }
                ImGui::SameLine();
                ImGui::Text(mat->getName().c_str());
                ImGui::PopID();
                matIndex += 1;
            }
        });

        DrawComponent<DirectionalLightComponent>("Directional Light", entity, [](auto& component) {
            ImGui::ColorEdit3("Light Color", glm::value_ptr(component.Color));
            ImGui::DragFloat("Ambient intensity", &component.Intensity.x, 0.01f, 0.0f, 1.0f);
            ImGui::DragFloat("Diffuse intensity", &component.Intensity.y, 0.01f, 0.0f, 1.0f);
            ImGui::DragFloat("Specular intensity", &component.Intensity.z, 0.01f, 0.0f, 1.0f);
            ImGui::DragFloat("Distance", &component.Distance, 1.0f);
            ImGui::DragFloat("Left", &component.Right, 1.0f);
            ImGui::DragFloat("Top", &component.Top, 1.0f);
            ImGui::DragFloat("Near", &component.Near, 1.0f);
            ImGui::DragFloat("Far", &component.Far, 1.0f);
        });
    }

    template<typename T>
    void SceneHierarchyPanel::displayAddComponentEntry(const std::string& entryName) {
        if (!m_selectionContext.hasComponent<T>()) {
            if (ImGui::MenuItem(entryName.c_str())) {
                m_selectionContext.addComponent<T>();
                ImGui::CloseCurrentPopup();
            }
        }
    }
}
