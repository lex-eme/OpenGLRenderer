#include "pch.h"

#include "Material.h"

namespace Bottleneck {
    Material::Material(const Ref<Shader>& shader)
        : m_shader(shader) {
        m_shader->setInt("u_Material.albedo", 0);
    }

    Material::Material(const Ref<Shader>& shader, const Ref<Texture>& albedo)
        : m_shader(shader), m_albedoTexture(albedo) {
        m_shader->setInt("u_Material.albedo", 0);
    }
}
