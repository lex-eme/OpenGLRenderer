#pragma once

#include <glad/glad.h>

#include "Bottleneck/Renderer/Texture.h"

namespace Bottleneck {
    class OpenGLTexture2D final : public Texture2D {
        std::filesystem::path m_path;
        std::string m_name;
        int32_t m_width;
        int32_t m_height;
        uint32_t m_RendererID{};
        GLint m_internalFormat;
        GLenum m_dataFormat;
        bool m_isLoaded = false;

    public:
        explicit OpenGLTexture2D(const std::string& name, uint32_t width, uint32_t height);
        explicit OpenGLTexture2D(const std::filesystem::path& path);
        ~OpenGLTexture2D() override;

        [[nodiscard]] uint32_t getWidth() const override { return m_width; }
        [[nodiscard]] uint32_t getHeight() const override { return m_height; }
        [[nodiscard]] uint32_t getRendererID() const override { return m_RendererID; }

        void setData(void* data, uint32_t size) override;

        void bind(uint32_t slot) const override;

        [[nodiscard]] bool isLoaded() const override { return m_isLoaded; }
        [[nodiscard]] const std::string& getName() const override { return m_name; }
        [[nodiscard]] const std::filesystem::path& getPath() const override { return m_path; }

        bool operator==(const Texture& other) const override {
            return m_RendererID == other.getRendererID();
        }
    };
}
