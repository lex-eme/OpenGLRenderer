#include "SceneHierarchyPanel.h"

#include <imgui/imgui.h>
#include <imgui/imgui_stdlib.h>
#include <glm/gtc/type_ptr.hpp>


namespace Bottleneck {
    SceneHierarchyPanel::SceneHierarchyPanel(const Ref<Scene>& context) {
        setContext(context);
    }

    void SceneHierarchyPanel::setContext(const Ref<Scene>& context) {
        m_context = context;
    }

    void SceneHierarchyPanel::onImGuiRender() {
        ImGui::Begin("Scene Hierarchy");

        m_context->m_registry.view<entt::entity>().each([&](auto entityID) {
            const Entity entity{entityID, m_context.get()};
            drawEntityNode(entity);
        });

        if (ImGui::IsMouseDown(0) && ImGui::IsWindowHovered())
            m_selectionContext = {};

        ImGui::End();

        ImGui::Begin("Properties");
        if (m_selectionContext) {
            drawComponents(m_selectionContext);
        }

        ImGui::End();
    }

    void SceneHierarchyPanel::drawEntityNode(Entity entity) {
        const auto& tag = entity.getComponent<TagComponent>().Tag;

        const ImGuiTreeNodeFlags flags = ((m_selectionContext == entity) ? ImGuiTreeNodeFlags_Selected : 0) |
                                         ImGuiTreeNodeFlags_OpenOnArrow;
        const bool opened = ImGui::TreeNodeEx(
            reinterpret_cast<void*>(static_cast<uint64_t>(static_cast<uint32_t>(entity))), flags, tag.c_str());
        if (ImGui::IsItemClicked()) {
            m_selectionContext = entity;
        }

        if (opened) {
            ImGui::TreePop();
        }
    }

    void SceneHierarchyPanel::drawComponents(Entity entity) {
        if (entity.hasComponent<TagComponent>()) {
            auto& tag = entity.getComponent<TagComponent>().Tag;
            ImGui::InputText("Tag", &tag);
        }

        if (entity.hasComponent<TransformComponent>()) {
            if (ImGui::TreeNodeEx(reinterpret_cast<void*>(typeid(TransformComponent).hash_code()),
                                  ImGuiTreeNodeFlags_DefaultOpen,
                                  "Transform")) {
                auto& transform = entity.getComponent<TransformComponent>().Transform;
                ImGui::DragFloat3("Position", glm::value_ptr(transform[3]), 0.1f);

                ImGui::TreePop();
            }
        }
    }
}
