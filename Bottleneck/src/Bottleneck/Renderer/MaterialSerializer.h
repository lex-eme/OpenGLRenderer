#pragma once
#include "Material.h"
#include "Bottleneck/Core/Core.h"

namespace Bottleneck {
    class MaterialSerializer {
        Ref<Material> m_material;

    public:
        MaterialSerializer(const Ref<Material>& material);

        void serialize(std::filesystem::path& filepath) const;
        void serializeRuntime(std::filesystem::path& filepath);

        bool deserialize(const std::filesystem::path& filepath) const;
        bool deserializeRuntime(const std::filesystem::path& filepath);
    };
}
