#pragma once

#include <filesystem>

#include "Bottleneck/Core/Core.h"
#include "Mesh.h"

namespace Bottleneck {
    class MeshImporter {
    public:
        static Ref<Mesh> Import(const std::filesystem::path& path);
    };
}
