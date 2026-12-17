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

    Ref<Shader> Shader::Create(const std::string& name, const std::filesystem::path& vertexSrc,
                               const std::filesystem::path& fragmentSrc) {
        switch (Renderer::GetAPI()) {
            case RendererAPI::API::None:
                assert(false);
                return nullptr;
            case RendererAPI::API::OpenGL:
                return CreateRef<OpenGLShader>(name, vertexSrc, fragmentSrc);
        }

        assert(false);
        return nullptr;
    }

    Ref<Shader> ShaderLibrary::Load(const std::filesystem::path& filepath) {
        if (is_directory(filepath)) {
            BN_CORE_WARN("'{0}' is not a file", filepath.string());
            return nullptr;
        }

        if (s_shaders.contains(filepath.filename().string())) {
            return s_shaders[filepath.filename().string()];
        }

        Ref<Shader> shader = Shader::Create(filepath);
        s_shaders[filepath.filename().string()] = shader;

        return shader;
    }
}
