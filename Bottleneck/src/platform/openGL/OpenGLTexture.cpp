#include "pch.h"

#include "OpenGLUtils.h"
#include "OpenGLTexture.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

namespace Bottleneck {
    OpenGLTexture2D::OpenGLTexture2D(const std::string& name, const uint32_t width, const uint32_t height)
        : m_name(name), m_width(width), m_height(height) {
        BN_PROFILE_FUNCTION();

        m_internalFormat = GL_RGBA8;
        m_dataFormat = GL_RGBA;

        glCall(glGenTextures(1, &m_RendererID));
        glCall(glBindTexture(GL_TEXTURE_2D, m_RendererID));

        glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR));
        glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR));

        glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT));
        glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT));

        glCall(glTexImage2D(GL_TEXTURE_2D, 0, m_internalFormat, m_width, m_height, 0, m_dataFormat, GL_UNSIGNED_BYTE, nullptr));
        glCall(glGenerateMipmap(GL_TEXTURE_2D));
    }

    OpenGLTexture2D::OpenGLTexture2D(const std::filesystem::path& path)
        : m_path(path), m_name(path.filename().string()) {
        BN_PROFILE_FUNCTION();

        int width;
        int height;
        int channels;

        stbi_set_flip_vertically_on_load(1);
        stbi_uc* data = nullptr; {
            BN_PROFILE_SCOPE("stbi_load - OpenGLTexture2D::OpenGLTexture2D(const std::string& path)");
            const auto p = path.string();
            data = stbi_load(p.c_str(), &width, &height, &channels, 0);
        }

        if (data) {
            m_isLoaded = true;
            m_width = width;
            m_height = height;

            GLint internalFormat = 0, dataFormat = 0;
            if (channels == 4) {
                // TODO: Add texture description files to set this correctly
                internalFormat = GL_SRGB_ALPHA;
                dataFormat = GL_RGBA;
            } else if (channels == 3) {
                // TODO: Add texture description files to set this correctly
                internalFormat = GL_SRGB8;
                dataFormat = GL_RGB;
            } else if (channels == 1) {
                internalFormat = GL_RED;
                dataFormat = GL_RED;
            }

            assert(internalFormat > 0 && dataFormat > 0);

            m_internalFormat = internalFormat;
            m_dataFormat = dataFormat;

            glCall(glGenTextures(1, &m_RendererID));
            glCall(glBindTexture(GL_TEXTURE_2D, m_RendererID));
            glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT));
            glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT));
            glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR));
            glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR));

            if (GLAD_GL_EXT_texture_filter_anisotropic) {
                GLfloat anisoSetting = 0.0f;
                glCall(glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, &anisoSetting));
                glCall(glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, anisoSetting));
            }

            assert(internalFormat != 0 && dataFormat != 0);

            glCall(glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, m_width, m_height, 0, dataFormat, GL_UNSIGNED_BYTE, data));
            glCall(glGenerateMipmap(GL_TEXTURE_2D));

            stbi_image_free(data);
        }
    }

    OpenGLTexture2D::~OpenGLTexture2D() {
        BN_PROFILE_FUNCTION();

        glCall(glDeleteTextures(1, &m_RendererID));
    }

    void OpenGLTexture2D::setData(void* data, const uint32_t size) {
        const uint32_t bytesPerPixel = m_dataFormat == GL_RGBA ? 4 : 3;
        assert(size == (m_width * m_height * bytesPerPixel));
        glCall(glBindTexture(GL_TEXTURE_2D, m_RendererID));
        glCall(glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, m_width, m_height, m_dataFormat, GL_UNSIGNED_BYTE, data));
        m_isLoaded = true;
    }

    void OpenGLTexture2D::bind(const uint32_t slot) const {
        BN_PROFILE_FUNCTION();

        glCall(glActiveTexture(GL_TEXTURE0 + slot));
        glCall(glBindTexture(GL_TEXTURE_2D, m_RendererID));
    }
}
