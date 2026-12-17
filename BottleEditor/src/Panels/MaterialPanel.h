#pragma once
#include "Bottleneck/Core/Core.h"
#include "Bottleneck/Renderer/Material.h"

namespace Bottleneck {
    class MaterialPanel {
        Ref<Material> m_selectedMaterial;

    public:
        MaterialPanel() = default;

        void onImGuiRender();

        [[nodiscard]] Ref<Material> getSelectedMaterial() const { return m_selectedMaterial; }
        void setSelectedMaterial(const Ref<Material>& material) { m_selectedMaterial = material; }
    };
}
