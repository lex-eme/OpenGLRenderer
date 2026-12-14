#pragma once
#include "Material.h"
#include "Bottleneck/Core/Core.h"

namespace Bottleneck {
    class MaterialSerializer {
        Ref<Material> m_material;

    public:
        MaterialSerializer(const Ref<Material>& material);

        void Serialize(const std::filesystem::path& filepath) const;
        void SerializeRuntime(const std::filesystem::path& filepath);

        bool Deserialize(const std::filesystem::path& filepath) const;
        bool DeserializeRuntime(const std::filesystem::path& filepath);
    };
}
