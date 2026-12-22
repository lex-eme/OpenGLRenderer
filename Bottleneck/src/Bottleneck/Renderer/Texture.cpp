#include "pch.h"

#include "Texture.h"

#include "Renderer.h"
#include "platform/openGL/OpenGLTexture.h"

namespace Bottleneck {
    Ref<Texture2D> Texture2D::Create(const std::string& name, uint32_t width, uint32_t height) {
        switch (Renderer::GetAPI()) {
            case RendererAPI::API::None:
                assert(false);
            case RendererAPI::API::OpenGL:
                return CreateRef<OpenGLTexture2D>(name, width, height);
        }

        assert(false);
    }

    Ref<Texture2D> Texture2D::Create(const std::filesystem::path& path) {
        switch (Renderer::GetAPI()) {
            case RendererAPI::API::None:
                assert(false);
            case RendererAPI::API::OpenGL:
                return CreateRef<OpenGLTexture2D>(path);
        }

        assert(false);
    }

    void TextureLibrary::Add(const Ref<Texture2D>& texture) {
        s_textures[texture->getName()] = texture;
    }

    Ref<Texture2D> TextureLibrary::Load(const std::filesystem::path& filepath) {
        BN_PROFILE_FUNCTION();

        if (is_directory(filepath) || filepath.empty()) {
            BN_CORE_WARN("'{0}' is not a file", filepath.string());
            return nullptr;
        }

        if (s_textures.contains(filepath.filename().string())) {
            return s_textures[filepath.filename().string()];
        }

        return Texture2D::Create(filepath);
    }

    Ref<Texture2D> TextureLibrary::Get(const std::string& name) {
        if (s_textures.contains(name)) {
            return s_textures[name];
        }

        return nullptr;
    }

    void TextureLibrary::Clear() {
        BN_PROFILE_FUNCTION();

        s_textures.clear();
    }
}
