#pragma once
#include "Shader.h"
#include "Texture.h"
#include "Bottleneck/Core/Core.h"

namespace Bottleneck {
    class Material {
        Ref<Shader> m_shader;
        Ref<Texture> m_albedoTexture;

    public:
        Material() = default;
        Material(const Ref<Shader>& shader);
        Material(const Ref<Shader>& shader, const Ref<Texture>& albedo);
        ~Material() = default;

        const Ref<Shader>& getShader() const { return m_shader; }
        void setAlbedo(const Ref<Texture>& albedo) { m_albedoTexture = albedo; }
        const Ref<Texture>& getAlbedo() const { return m_albedoTexture; }
    };
}
