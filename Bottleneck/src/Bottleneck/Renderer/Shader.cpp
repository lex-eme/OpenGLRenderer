#include "pch.h"

#include "Shader.h"

#include "Renderer.h"
#include "platform/openGL/OpenGLShader.h"

namespace Bottleneck {
    Ref<Shader> Shader::Create(const std::filesystem::path& filepath) {
        switch (Renderer::GetAPI()) {
            case RendererAPI::API::None:
                assert(false);
                return nullptr;
            case RendererAPI::API::OpenGL:
                return CreateRef<OpenGLShader>(filepath);
        }

        assert(false);
        return nullptr;
    }

    Ref<Shader> ShaderLibrary::Load(const std::filesystem::path& filepath) {
        BN_PROFILE_FUNCTION();

        if (is_directory(filepath) || filepath.empty()) {
            BN_CORE_WARN("'{0}' is not a file", filepath.string());
            return nullptr;
        }

        if (s_shaders.contains(filepath.filename().string())) {
            return s_shaders[filepath.filename().string()];
        }

        Ref<Shader> shader = Shader::Create(filepath);
        s_shaders[filepath.filename().string()] = shader;

        shader->setUniformBufferBinding("Camera", 0);
        shader->setUniformBufferBinding("DirectionalLight", 1);

        return shader;
    }

    void ShaderLibrary::Clear() {
        BN_PROFILE_FUNCTION();

        s_shaders.clear();
    }
}
