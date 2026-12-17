#include "MaterialPanel.h"

#include "Bottleneck/Core/Log.h"
#include "Bottleneck/Debug/Instrumentor.h"
#include "Bottleneck/Renderer/MaterialSerializer.h"
#include "imgui/imgui.h"

namespace Bottleneck {
    extern const std::filesystem::path g_AssetPath;

    void MaterialPanel::onImGuiRender() {
        BN_PROFILE_FUNCTION();

        ImGui::Begin("Material");

        if (m_selectedMaterial) {
            ImGui::Columns(2);
            ImGui::SetColumnWidth(0, 75);

            ImGui::Text("Name");
            ImGui::Text("Albedo");

            ImGui::NextColumn();
            ImGui::Text(m_selectedMaterial->getName().c_str());
            if (ImGui::Button("tex")) {
                BN_INFO("Texture button clicked!");
            }

            if (ImGui::BeginDragDropTarget()) {
                if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("CONTENT_BROWSER_ITEM")) {
                    const char* path = static_cast<const char*>(payload->Data);
                    const std::filesystem::path texturePath = std::filesystem::path(g_AssetPath) / path;

                    const Ref<Texture2D> texture = TextureLibrary::Load(texturePath.string());

                    if (texture->isLoaded()) {
                        m_selectedMaterial->setAlbedo(texture);
                    } else {
                        BN_WARN("Could not load texture: '{0}'", texturePath.filename().string());
                    }
                }
                ImGui::EndDragDropTarget();
            }

            ImGui::SameLine();
            ImGui::Text(m_selectedMaterial->m_albedo
                            ? m_selectedMaterial->m_albedo->getPath().filename().c_str()
                            : "None");

            ImGui::Columns(1);

            if (ImGui::Button("Save")) {
                const MaterialSerializer serializer(m_selectedMaterial);
                serializer.serialize(m_selectedMaterial->m_path);
            }
        }

        ImGui::End();
    }
}
