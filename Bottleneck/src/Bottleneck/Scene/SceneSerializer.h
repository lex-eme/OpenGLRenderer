#pragma once

#include <filesystem>

#include "Bottleneck/Core/Core.h"
#include "Bottleneck/Scene/Scene.h"

namespace Bottleneck {
    class SceneSerializer {
        Ref<Scene> m_scene;

    public:
        SceneSerializer(const Ref<Scene>& scene);

        void serialize(const std::filesystem::path& filepath) const;
        void serializeRuntime(const std::filesystem::path& filepath);

        bool deserialize(const std::filesystem::path& filepath) const;
        bool deserializeRuntime(const std::filesystem::path& filepath);
    };
}
