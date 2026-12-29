#include "pch.h"

#include "OpenGLUtils.h"
#include "OpenGLFramebuffer.h"

/*
 * glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, format, type, nullptr)
 * internalFormat is how the data is stored in the GPU
 * format is how the data is stored on the CPU ("the pixel data"). format determines the composition of each element in data
 * type is the data type of the pixel data
 */

namespace Bottleneck {
    static constexpr uint32_t s_MaxFramebufferSize = 8192;

    namespace Utils {
        static GLenum TextureTarget(const bool multisampled) {
            return multisampled ? GL_TEXTURE_2D_MULTISAMPLE : GL_TEXTURE_2D;
        }

        static void CreateTextures(bool multisampled, uint32_t* outID, const uint32_t count) {
            glCall(glGenTextures(count, outID));
        }

        static void CreateRenderBuffers(bool multisampled, uint32_t* outID, const uint32_t count) {
            glCall(glGenRenderbuffers(count, outID));
            glCall(glBindRenderbuffer(GL_RENDERBUFFER, *outID));
        }

        static void BindTexture(const bool multisampled, const uint32_t id) {
            glCall(glBindTexture(TextureTarget(multisampled), id));
        }

        static void BindRenderbuffer(bool multisampled, const uint32_t id) {
            glCall(glBindRenderbuffer(GL_RENDERBUFFER, id));
        }

        static void AttachColorTexture(const uint32_t id, const int samples, const GLenum internalFormat,
                                       const GLenum format, const uint32_t width, const uint32_t height,
                                       const int index) {
            const bool multisampled = samples > 1;
            if (multisampled) {
                glCall(
                    glTexImage2DMultisample(GL_TEXTURE_2D_MULTISAMPLE, samples, internalFormat, width, height, GL_TRUE))
                ;
            } else {
                glCall(
                    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, format, GL_UNSIGNED_BYTE, nullptr))
                ;

                glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR));
                glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR));
                glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE));
                glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE));
            }

            glCall(
                glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + index, TextureTarget(multisampled), id, 0
                ));
        }

        static void AttachDepthTexture(const uint32_t id, const int samples, const GLenum format,
                                       const GLenum attachmentType, const uint32_t width, const uint32_t height) {
            const bool multisampled = samples > 1;
            if (multisampled) {
                glCall(
                    glTexImage2DMultisample(GL_TEXTURE_2D_MULTISAMPLE, samples, format, width, height, GL_TRUE))
                ;
            } else {
                glCall(
                    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_FLOAT, nullptr))
                ;

                glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST));
                glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST));
                glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER));
                glCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER));
                constexpr float borderColor[] = {1.0f, 1.0f, 1.0f, 1.0f};
                glCall(glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor));
            }

            glCall(
                glFramebufferTexture2D(GL_FRAMEBUFFER, attachmentType, TextureTarget(multisampled), id, 0
                ));
        }

        static void AttachDepthRenderbuffer(const uint32_t id, const int samples, const GLenum format,
                                            const GLenum attachmentType, const uint32_t width, const uint32_t height) {
            const bool multisampled = samples > 1;
            if (multisampled) {
                glCall(glRenderbufferStorageMultisample(GL_RENDERBUFFER, samples, format, width, height));
            } else {
                // Depth and stencil buffer as renderbuffer
                glCall(glRenderbufferStorage(GL_RENDERBUFFER, format, width, height));
                glCall(glBindRenderbuffer(GL_RENDERBUFFER, 0));
            }

            glCall(glFramebufferRenderbuffer(GL_FRAMEBUFFER, attachmentType, GL_RENDERBUFFER, id));
        }

        static bool IsDepthFormat(const FramebufferTextureFormat format) {
            switch (format) {
                case FramebufferTextureFormat::DEPTH24STENCIL8: return true;
                case FramebufferTextureFormat::DEPTH_TEXTURE: return true;
            }

            return false;
        }
    }

    OpenGLFramebuffer::OpenGLFramebuffer(const FramebufferSpecification& spec)
        : m_specification(spec) {
        BN_PROFILE_FUNCTION();

        for (auto spec: m_specification.Attachments.Attachments) {
            if (!Utils::IsDepthFormat(spec.TextureFormat))
                m_colorAttachmentSpecifications.emplace_back(spec);
            else
                m_depthAttachmentSpecification = spec;
        }

        Invalidate();
    }

    OpenGLFramebuffer::~OpenGLFramebuffer() {
        glCall(glDeleteFramebuffers(1, &m_rendererID));
        glCall(glDeleteTextures(m_colorAttachments.size(), m_colorAttachments.data()));
        glCall(glDeleteTextures(1, &m_depthAttachment)); // TODO: m_depthAttachment can be a RenderBuffer or a Texture
    }

    void OpenGLFramebuffer::Invalidate() {
        assert(m_specification.Width > 0 && m_specification.Height > 0);

        BN_PROFILE_FUNCTION();

        if (m_rendererID) {
            glCall(glDeleteFramebuffers(1, &m_rendererID));
            glCall(glDeleteTextures(m_colorAttachments.size(), m_colorAttachments.data()));
            glCall(glDeleteRenderbuffers(1, &m_depthAttachment));

            m_colorAttachments.clear();
            m_depthAttachment = 0;
        }

        glCall(glGenFramebuffers(1, &m_rendererID));
        glCall(glBindFramebuffer(GL_FRAMEBUFFER, m_rendererID));

        const bool multisample = m_specification.Samples > 1;

        // Attachments
        if (!m_colorAttachmentSpecifications.empty()) {
            m_colorAttachments.resize(m_colorAttachmentSpecifications.size());
            Utils::CreateTextures(multisample, m_colorAttachments.data(), m_colorAttachments.size());

            for (size_t i = 0; i < m_colorAttachments.size(); i++) {
                Utils::BindTexture(multisample, m_colorAttachments[i]);
                switch (m_colorAttachmentSpecifications[i].TextureFormat) {
                    case FramebufferTextureFormat::RGBA8:
                        Utils::AttachColorTexture(m_colorAttachments[i], m_specification.Samples, GL_RGBA8, GL_RGBA,
                                                  m_specification.Width, m_specification.Height, i);
                        break;
                    case FramebufferTextureFormat::RED_INTEGER:
                        Utils::AttachColorTexture(m_colorAttachments[i], m_specification.Samples, GL_R32I,
                                                  GL_RED_INTEGER, m_specification.Width, m_specification.Height, i);
                        break;
                }
            }
        }

        if (m_depthAttachmentSpecification.TextureFormat != FramebufferTextureFormat::None) {
            switch (m_depthAttachmentSpecification.TextureFormat) {
                case FramebufferTextureFormat::DEPTH24STENCIL8:
                    Utils::CreateRenderBuffers(multisample, &m_depthAttachment, 1);
                    Utils::BindRenderbuffer(multisample, m_depthAttachment);
                    Utils::AttachDepthRenderbuffer(m_depthAttachment, m_specification.Samples, GL_DEPTH24_STENCIL8,
                                                   GL_DEPTH_STENCIL_ATTACHMENT, m_specification.Width,
                                                   m_specification.Height);
                    break;
                case FramebufferTextureFormat::DEPTH_TEXTURE:
                    Utils::CreateTextures(multisample, &m_depthAttachment, 1);
                    Utils::BindTexture(multisample, m_depthAttachment);
                    Utils::AttachDepthTexture(m_depthAttachment, m_specification.Samples, GL_DEPTH_COMPONENT,
                                              GL_DEPTH_ATTACHMENT, m_specification.Width, m_specification.Height);
                    break;
            }
        }

        if (m_colorAttachments.size() > 1) {
            assert(m_colorAttachments.size() <= 4);
            GLenum buffers[4] = {
                GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1, GL_COLOR_ATTACHMENT2, GL_COLOR_ATTACHMENT3
            };
            glCall(glDrawBuffers(m_colorAttachments.size(), buffers));
        } else if (m_colorAttachments.empty()) {
            // Only depth-pass
            glCall(glDrawBuffer(GL_NONE));
        }

        if (const GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER); status != GL_FRAMEBUFFER_COMPLETE) {
            switch (status) {
                case GL_FRAMEBUFFER_UNDEFINED:
                    // Default framebuffer does not exist
                    BN_CORE_ERROR("GL_FRAMEBUFFER_UNDEFINED");
                    break;
                case GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT:
                    // One of the attachment points is incomplete (e.g., 0x0 texture or unallocated storage)
                    BN_CORE_ERROR("GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT");
                    break;
                case GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT:
                    // No images (textures or renderbuffers) are attached to the FBO
                    BN_CORE_ERROR("GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT");
                    break;
                case GL_FRAMEBUFFER_INCOMPLETE_DRAW_BUFFER:
                    // A color attachment enabled via glDrawBuffers has no image attached
                    BN_CORE_ERROR("GL_FRAMEBUFFER_INCOMPLETE_DRAW_BUFFER");
                    break;
                case GL_FRAMEBUFFER_INCOMPLETE_READ_BUFFER:
                    // The attachment specified by glReadBuffer has no image attached
                    BN_CORE_ERROR("GL_FRAMEBUFFER_INCOMPLETE_READ_BUFFER");
                    break;
                case GL_FRAMEBUFFER_UNSUPPORTED:
                    // The combination of internal formats is not supported by your GPU driver
                    BN_CORE_ERROR("GL_FRAMEBUFFER_UNSUPPORTED");
                    break;
                case GL_FRAMEBUFFER_INCOMPLETE_MULTISAMPLE:
                    // Attachments have different sample counts or fixed sample locations
                    BN_CORE_ERROR("GL_FRAMEBUFFER_INCOMPLETE_MULTISAMPLE");
                    break;
                case GL_FRAMEBUFFER_INCOMPLETE_LAYER_TARGETS:
                    // Layered vs. non-layered attachments are mixed, or layer counts don't match
                    BN_CORE_ERROR("GL_FRAMEBUFFER_INCOMPLETE_LAYER_TARGETS");
                    break;
                default:
                    // Unknown error (or 0 if an OpenGL error occurred during the call itself)
                    BN_CORE_ERROR("WTF");
                    break;
            }
        }
        assert(glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE);

        glCall(glBindFramebuffer(GL_FRAMEBUFFER, 0));
    }


    void OpenGLFramebuffer::bind() {
        BN_PROFILE_FUNCTION();

        glCall(glBindFramebuffer(GL_FRAMEBUFFER, m_rendererID));
        glCall(glViewport(0, 0, m_specification.Width, m_specification.Height));
    }

    void OpenGLFramebuffer::unbind() {
        BN_PROFILE_FUNCTION();

        glCall(glBindFramebuffer(GL_FRAMEBUFFER, 0));
    }

    void OpenGLFramebuffer::resize(const uint32_t width, const uint32_t height) {
        BN_PROFILE_FUNCTION();

        if (width == 0 || height == 0 || width > s_MaxFramebufferSize || height > s_MaxFramebufferSize) {
            BN_CORE_WARN("Attempted to resize framebuffer to {0}, {1}", width, height);
            return;
        }

        m_specification.Width = width;
        m_specification.Height = height;

        Invalidate();
    }

    int OpenGLFramebuffer::readPixel(const uint32_t attachmentIndex, const int x, const int y) {
        assert(attachmentIndex < m_colorAttachments.size());

        BN_PROFILE_FUNCTION();

        glCall(glReadBuffer(GL_COLOR_ATTACHMENT0 + attachmentIndex));
        int pixelData;
        glCall(glReadPixels(x, y, 1, 1, GL_RED_INTEGER, GL_INT, &pixelData));
        return pixelData;
    }

    void OpenGLFramebuffer::blitFramebufferIn(const Ref<Framebuffer>& dst) {
        glCall(glBindFramebuffer(GL_READ_FRAMEBUFFER, m_rendererID));
        glCall(glBindFramebuffer(GL_DRAW_FRAMEBUFFER, dst->getRendererID()));
        glCall(
            glBlitFramebuffer(0, 0, m_specification.Width, m_specification.Height, 0, 0,dst->getSpecification().Width,
                dst->getSpecification().Height, GL_COLOR_BUFFER_BIT,GL_NEAREST));
    }

    void OpenGLFramebuffer::blitFramebufferInWindowFramebuffer() {
        glCall(glBindFramebuffer(GL_READ_FRAMEBUFFER, m_rendererID));
        glCall(glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0));
        glCall(
            glBlitFramebuffer(0, 0, m_specification.Width, m_specification.Height, 0, 0, m_specification.Width,
                m_specification.Height,GL_COLOR_BUFFER_BIT, GL_NEAREST));
    }

    void OpenGLFramebuffer::clearAttachment(const uint32_t attachmentIndex, const int value) {
        assert(attachmentIndex < m_colorAttachments.size());

        BN_PROFILE_FUNCTION();

        constexpr GLenum buffers[4] = {
            GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1, GL_COLOR_ATTACHMENT2, GL_COLOR_ATTACHMENT3
        };
        glCall(glDrawBuffers(m_colorAttachments.size(), buffers));
        glCall(glClearBufferiv(GL_COLOR, attachmentIndex, &value));
    }

    void OpenGLFramebuffer::bindColorAttachment(const uint32_t attachmentIndex, const uint32_t slot) {
        assert(attachmentIndex < m_colorAttachments.size());

        BN_PROFILE_FUNCTION();

        glCall(glActiveTexture(GL_TEXTURE0 + slot));
        glCall(glBindTexture(GL_TEXTURE_2D, m_colorAttachments[attachmentIndex]));
    }

    void OpenGLFramebuffer::bindDepthAttachment(const uint32_t slot) {
        // TODO: check that the depth attachment is a texture (and not a renderbuffer)

        BN_PROFILE_FUNCTION();

        glCall(glActiveTexture(GL_TEXTURE0 + slot));
        glCall(glBindTexture(GL_TEXTURE_2D, m_depthAttachment));
    }
}
