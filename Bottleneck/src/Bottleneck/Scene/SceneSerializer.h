#pragma once

#include <filesystem>

#include "Bottleneck/Core/Core.h"
#include "Bottleneck/Scene/Scene.h"

namespace Bottleneck {
    class SceneSerializer {
        Ref<Scene> m_Scene;

    public:
        SceneSerializer(const Ref<Scene>& scene);

        void Serialize(const std::filesystem::path& filepath) const;
        void SerializeRuntime(const std::filesystem::path& filepath);

        bool Deserialize(const std::filesystem::path& filepath);
        bool DeserializeRuntime(const std::filesystem::path& filepath);
    };
}
