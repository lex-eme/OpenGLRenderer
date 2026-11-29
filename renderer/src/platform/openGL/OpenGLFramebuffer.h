#pragma once
#include "Bottleneck/Renderer/Framebuffer.h"

namespace Bottleneck {
    class OpenGLFramebuffer final : public Framebuffer {
        uint32_t m_rendererID;
        uint32_t m_colorAttachment, m_depthAttachment;
        FramebufferSpecification m_specification;

    public:
        explicit OpenGLFramebuffer(const FramebufferSpecification& spec);
        ~OpenGLFramebuffer() override;

        void Invalidate();

        void bind() override;
        void unbind() override;
        [[nodiscard]] uint32_t getColorAttachmentRendererID() const override { return m_colorAttachment; }
        [[nodiscard]] const FramebufferSpecification& getSpecification() const override { return m_specification; }
    };
}
