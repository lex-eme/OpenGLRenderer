#include "ContentBrowserPanel.h"

#include <imgui/imgui.h>

#include "Bottleneck/Debug/Instrumentor.h"

namespace Bottleneck {
    // Once we have projects, change this
    extern const std::filesystem::path g_AssetPath = "assets";

    ContentBrowserPanel::ContentBrowserPanel()
        : m_currentDirectory(g_AssetPath) {
        m_directoryIcon = Texture2D::Create("Resources/Icons/ContentBrowser/DirectoryIcon.png");
        m_fileIcon = Texture2D::Create("Resources/Icons/ContentBrowser/FileIcon.png");
    }

    void ContentBrowserPanel::OnImGuiRender() {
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
            auto relativePath = std::filesystem::relative(path, g_AssetPath);
            std::string filenameString = relativePath.filename().string();

            const Ref<Texture2D> icon = directoryEntry.is_directory() ? m_directoryIcon : m_fileIcon;
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
            ImGui::ImageButton(filenameString.c_str(), icon->getRendererID(), {thumbnailSize, thumbnailSize}, {0, 1},
                               {1, 0});

            if (ImGui::BeginDragDropSource()) {
                const char* itemPath = relativePath.c_str();
                ImGui::SetDragDropPayload("CONTENT_BROWSER_ITEM", itemPath, (strlen(itemPath) + 1) * sizeof(wchar_t));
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

        ImGui::Columns(1);

        ImGui::SliderFloat("Thumbnail Size", &thumbnailSize, 16, 512);
        ImGui::SliderFloat("Padding", &padding, 0, 32);

        // TODO: status bar
        ImGui::End();
    }
}
