#pragma once
#include <filesystem>

#include "MaterialPanel.h"
#include "Bottleneck/Core/Core.h"
#include "Bottleneck/Renderer/Texture.h"

namespace Bottleneck {
    class ContentBrowserPanel {
        std::filesystem::path m_currentDirectory;
        std::string m_inputText;

        Ref<Texture2D> m_directoryIcon;
        Ref<Texture2D> m_fileIcon;

        MaterialPanel* m_materialPanel;

    public:
        ContentBrowserPanel();

        void setContext(MaterialPanel* materialPanel) { m_materialPanel = materialPanel; }
        void onImGuiRender();
    };
}
