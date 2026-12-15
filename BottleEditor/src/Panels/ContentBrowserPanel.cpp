#include "ContentBrowserPanel.h"

#include <imgui/imgui.h>
#include <imgui/imgui_stdlib.h>

#include "Bottleneck/Core/Log.h"
#include "Bottleneck/Debug/Instrumentor.h"
#include "Bottleneck/Renderer/Material.h"
#include "Bottleneck/Renderer/MaterialSerializer.h"

namespace Bottleneck {
    // Once we have projects, change this
    extern const std::filesystem::path g_AssetPath = "assets";

    ContentBrowserPanel::ContentBrowserPanel()
        : m_currentDirectory(g_AssetPath) {
        m_directoryIcon = Texture2D::Create("Resources/Icons/ContentBrowser/DirectoryIcon.png");
        m_fileIcon = Texture2D::Create("Resources/Icons/ContentBrowser/FileIcon.png");
    }

    void ContentBrowserPanel::onImGuiRender() {
        BN_PROFILE_FUNCTION();

        ImGui::Begin("Content Browser");

        if (m_currentDirectory != std::filesystem::path(g_AssetPath)) {
            if (ImGui::Button("<-")) {
                m_currentDirectory = m_currentDirectory.parent_path();
            }
        }

        static float padding = 8.0f;
        static float thumbnailSize = 64.0f;
        const float cellSize = thumbnailSize + padding;

        const float panelWidth = ImGui::GetContentRegionAvail().x;
        int columnCount = static_cast<int>(panelWidth / cellSize);
        if (columnCount < 1)
            columnCount = 1;

        ImGui::Columns(columnCount, 0, false);

        for (auto& directoryEntry: std::filesystem::directory_iterator(m_currentDirectory)) {
            const auto& path = directoryEntry.path();
            std::string filenameString = path.filename().string();

            const Ref<Texture2D> icon = directoryEntry.is_directory() ? m_directoryIcon : m_fileIcon;
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
            ImGui::ImageButton(filenameString.c_str(), icon->getRendererID(), {thumbnailSize, thumbnailSize}, {0, 1},
                               {1, 0});

            if (ImGui::BeginDragDropSource()) {
                auto relativePath = std::filesystem::relative(path, g_AssetPath);
                ImGui::SetDragDropPayload("CONTENT_BROWSER_ITEM", relativePath.c_str(),
                                          (relativePath.native().size() + 1) * sizeof(
                                              std::filesystem::path::value_type));
                ImGui::EndDragDropSource();
            }

            ImGui::PopStyleColor();
            if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
                if (directoryEntry.is_directory()) {
                    m_currentDirectory /= path.filename();
                }
            }

            ImGui::TextWrapped(filenameString.c_str());
            ImGui::NextColumn();
        }

        // Right-click on blank space
        bool showNewMaterialPopup = false;
        const ImGuiPopupFlags flags = ImGuiPopupFlags_MouseButtonRight | ImGuiPopupFlags_NoOpenOverItems;
        if (ImGui::BeginPopupContextWindow(nullptr, flags)) {
            if (ImGui::MenuItem("Create new material")) {
                showNewMaterialPopup = true;
            }
            ImGui::EndPopup();
        }

        if (showNewMaterialPopup) {
            ImGui::OpenPopup("NewMaterial");
        }

        if (ImGui::BeginPopupModal("NewMaterial", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::Text("Material name:");

            if (ImGui::IsWindowAppearing()) {
                ImGui::SetKeyboardFocusHere();
            }

            const bool enter_pressed = ImGui::InputText("##value", &m_inputText, ImGuiInputTextFlags_EnterReturnsTrue);

            if (enter_pressed || ImGui::Button("OK", ImVec2(120, 0))) {
                BN_INFO("Material name: {0}", m_inputText);
                const Ref<Material> material = CreateRef<Material>(m_inputText);
                const MaterialSerializer serializer(material);
                auto p = m_currentDirectory / std::filesystem::path(m_inputText);
                serializer.serialize(p);
                m_inputText.clear();
                ImGui::CloseCurrentPopup();
            }

            ImGui::SameLine();
            if (ImGui::Button("Cancel", ImVec2(120, 0))) {
                ImGui::CloseCurrentPopup();
            }

            ImGui::EndPopup();
        }

        ImGui::Columns(1);

        // TODO: status bar
        ImGui::End();
    }
}
