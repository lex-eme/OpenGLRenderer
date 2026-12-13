#pragma once
#include "Shader.h"
#include "Bottleneck/Core/Core.h"

namespace Bottleneck {
    class Material {
        Ref<Shader> m_shader;

    public:
        Material() = default;
        Material(const Ref<Shader>& shader);
        ~Material() = default;

        const Ref<Shader>& getShader() const { return m_shader; }
    };
}
