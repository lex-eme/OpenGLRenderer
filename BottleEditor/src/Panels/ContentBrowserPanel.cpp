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
        m_directoryIcon = TextureLibrary::Load("Resources/Icons/ContentBrowser/DirectoryIcon.png");
        m_fileIcon = TextureLibrary::Load("Resources/Icons/ContentBrowser/FileIcon.png");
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
            if (ImGui::ImageButton(filenameString.c_str(), icon->getRendererID(), {thumbnailSize, thumbnailSize},
                                   {0, 1}, {1, 0})) {
                if (path.extension() == ".mat" && m_materialPanel != nullptr) {
                    if (auto material = MaterialLibrary::Load(path)) {
                        m_materialPanel->setSelectedMaterial(material);
                    }
                }
            }

            if (ImGui::BeginDragDropSource()) {
                auto relativePath = std::filesystem::relative(path, g_AssetPath);
                const std::filesystem::path::value_type* itemPath = relativePath.c_str();
                ImGui::SetDragDropPayload("CONTENT_BROWSER_ITEM", itemPath,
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

            if (ImGui::InputText("##value", &m_inputText, ImGuiInputTextFlags_EnterReturnsTrue)
                || ImGui::Button("OK", ImVec2(120, 0))) {
                auto materialPath = m_currentDirectory / std::filesystem::path(m_inputText);
                const Ref<Material> material = CreateRef<Material>(materialPath);
                const MaterialSerializer serializer(material);
                serializer.serialize(materialPath);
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
