#include "pch.h"

#include "Material.h"

namespace Bottleneck {
    Material::Material(const Ref<Shader>& shader)
        : m_shader(shader) {
    }
}
