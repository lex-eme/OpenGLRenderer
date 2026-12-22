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
            static float columnWidth = 75.0f;

            ImGui::Columns(2);
            ImGui::SetColumnWidth(0, columnWidth);

            ImGui::Text("Name");
            ImGui::NextColumn();
            ImGui::Text(m_selectedMaterial->getName().c_str());
            ImGui::NextColumn();

            ImGui::Text("Type");
            ImGui::NextColumn();

            // Type combo box
            const char* matType[] = {"Unlit", "Lit"};
            const char* currentMaterialTypeString = matType[static_cast<int>(m_selectedMaterial->getType())];
            if (ImGui::BeginCombo("##Type", currentMaterialTypeString)) {
                for (int i = 0; i < 2; i++) {
                    const bool isSelected = currentMaterialTypeString == matType[i];
                    if (ImGui::Selectable(matType[i], isSelected)) {
                        currentMaterialTypeString = matType[i];
                        m_selectedMaterial->setType(static_cast<MaterialType>(i));
                    }

                    if (isSelected)
                        ImGui::SetItemDefaultFocus();
                }

                ImGui::EndCombo();
            }
            ImGui::NextColumn();

            ImGui::Text("Albedo");
            ImGui::NextColumn();

            // Albedo texture
            if (ImGui::Button("Albedo")) {
                m_selectedMaterial->setAlbedo(TextureLibrary::Get("White"));
            }
            if (ImGui::BeginDragDropTarget()) {
                if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("CONTENT_BROWSER_ITEM")) {
                    const std::filesystem::path::value_type* path = static_cast<std::filesystem::path::value_type*>(
                        payload->Data);
                    std::filesystem::path relPath = std::filesystem::path(path);
                    const std::filesystem::path texturePath = std::filesystem::path(g_AssetPath) / relPath;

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
            ImGui::Text(m_selectedMaterial->m_albedo->getName().c_str());
            ImGui::NextColumn();

            ImGui::Text("Opacity");
            ImGui::NextColumn();

            // Opacity texture
            if (ImGui::Button("Opacity")) {
                m_selectedMaterial->setOpacity(TextureLibrary::Get("White"));
            }
            if (ImGui::BeginDragDropTarget()) {
                if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("CONTENT_BROWSER_ITEM")) {
                    const std::filesystem::path::value_type* path = static_cast<std::filesystem::path::value_type*>(
                        payload->Data);
                    std::filesystem::path relPath = std::filesystem::path(path);
                    const std::filesystem::path texturePath = std::filesystem::path(g_AssetPath) / relPath;

                    const Ref<Texture2D> texture = TextureLibrary::Load(texturePath.string());

                    if (texture->isLoaded()) {
                        m_selectedMaterial->setOpacity(texture);
                    } else {
                        BN_WARN("Could not load texture: '{0}'", texturePath.filename().string());
                    }
                }
                ImGui::EndDragDropTarget();
            }

            ImGui::SameLine();
            ImGui::Text(m_selectedMaterial->m_opacity->getName().c_str());
            ImGui::NextColumn();

            ImGui::Text("Emissive");
            ImGui::NextColumn();

            // Emissive texture
            if (ImGui::Button("Emissive")) {
                m_selectedMaterial->setEmissive(TextureLibrary::Get("Black"));
            }
            if (ImGui::BeginDragDropTarget()) {
                if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("CONTENT_BROWSER_ITEM")) {
                    const std::filesystem::path::value_type* path = static_cast<std::filesystem::path::value_type*>(
                        payload->Data);
                    std::filesystem::path relPath = std::filesystem::path(path);
                    const std::filesystem::path texturePath = std::filesystem::path(g_AssetPath) / relPath;

                    const Ref<Texture2D> texture = TextureLibrary::Load(texturePath.string());

                    if (texture->isLoaded()) {
                        m_selectedMaterial->setEmissive(texture);
                    } else {
                        BN_WARN("Could not load texture: '{0}'", texturePath.filename().string());
                    }
                }
                ImGui::EndDragDropTarget();
            }

            ImGui::SameLine();
            ImGui::Text(m_selectedMaterial->m_emissive->getName().c_str());
            ImGui::NextColumn();

            ImGui::Text("Specular");
            ImGui::NextColumn();

            // Specular texture
            if (ImGui::Button("Specular")) {
                m_selectedMaterial->setSpecular(TextureLibrary::Get("Black"));
            }
            if (ImGui::BeginDragDropTarget()) {
                if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("CONTENT_BROWSER_ITEM")) {
                    const std::filesystem::path::value_type* path = static_cast<std::filesystem::path::value_type*>(
                        payload->Data);
                    std::filesystem::path relPath = std::filesystem::path(path);
                    const std::filesystem::path texturePath = std::filesystem::path(g_AssetPath) / relPath;

                    const Ref<Texture2D> texture = TextureLibrary::Load(texturePath.string());

                    if (texture->isLoaded()) {
                        m_selectedMaterial->setSpecular(texture);
                    } else {
                        BN_WARN("Could not load texture: '{0}'", texturePath.filename().string());
                    }
                }
                ImGui::EndDragDropTarget();
            }

            ImGui::SameLine();
            ImGui::Text(m_selectedMaterial->m_specular->getName().c_str());
            ImGui::NextColumn();

            ImGui::Columns(1);

            ImGui::DragFloat("Shininess", &m_selectedMaterial->m_shininess, 2.0f, 8.0f, 256.0f);

            if (ImGui::Button("Save")) {
                const MaterialSerializer serializer(m_selectedMaterial);
                serializer.serialize(m_selectedMaterial->m_path);
            }
        }

        ImGui::End();
    }
}
