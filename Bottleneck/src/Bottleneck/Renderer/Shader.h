#pragma once

#include <filesystem>
#include <string>
#include <unordered_map>

#include <glm/glm.hpp>

#include "Bottleneck/Core/Core.h"

namespace Bottleneck {
    class Shader {
    public:
        virtual ~Shader() = default;

        virtual void bind() const = 0;
        virtual void unbind() const = 0;

        virtual void setInt(const std::string& name, int value) = 0;
        virtual void setIntArray(const std::string& name, int* values, uint32_t count) = 0;
        virtual void setFloat(const std::string& name, float value) = 0;
        virtual void setFloat3(const std::string& name, const glm::vec3& value) = 0;
        virtual void setFloat4(const std::string& name, const glm::vec4& value) = 0;
        virtual void setMat4(const std::string& name, const glm::mat4& value) = 0;

        virtual void setUniformBufferBinding(const std::string& name, uint32_t bindingPoint) = 0;

        [[nodiscard]] virtual const std::string& getName() const = 0;
        [[nodiscard]] virtual const std::filesystem::path& getPath() const = 0;

        static Ref<Shader> Create(const std::filesystem::path& filepath);
        static Ref<Shader> Create(const std::string& name, const std::filesystem::path& vertexSrc,
                                  const std::filesystem::path& fragmentSrc);
    };

    class ShaderLibrary {
        std::unordered_map<std::string, Ref<Shader>> m_shaders;

    public:
        void add(const std::string& name, const Ref<Shader>& shader);
        void add(const Ref<Shader>& shader);

        Ref<Shader> load(const std::filesystem::path& filepath);
        Ref<Shader> load(const std::string& name, const std::filesystem::path& filepath);

        Ref<Shader> get(const std::string& name);
    };
}
