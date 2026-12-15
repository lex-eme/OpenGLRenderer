#include "pch.h"

#include "Material.h"

namespace Bottleneck {
    Material::Material(const std::string& name)
        : m_name(name) {
    }

    Material::Material(const Ref<Shader>& shader, const std::string& name)
        : m_name(name), m_shader(shader) {
        // TODO: find a better way to set this up
        m_shader->setInt("u_Material.albedo", 0);
    }

    void Material::bind() const {
        m_shader->bind();
    }

    void Material::bindUniforms() {
        for (auto& [name, value]: m_savedProperties.Ints) {
            m_shader->setInt(name, value);
        }

        for (auto& [name, value]: m_savedProperties.Floats) {
            m_shader->setFloat(name, value);
        }

        for (auto& [name, value]: m_savedProperties.Float3s) {
            m_shader->setFloat3(name, value);
        }

        for (auto& [name, value]: m_savedProperties.Float4s) {
            m_shader->setFloat4(name, value);
        }

        int index = 0;
        for (const auto& value: m_savedProperties.Textures | std::views::values) {
            value->bind(index);
            index += 1;
        }
    }
}
