#pragma once
#include "Bottleneck/Renderer/Framebuffer.h"

namespace Bottleneck {
    class OpenGLFramebuffer final : public Framebuffer {
        uint32_t m_rendererID{};
        uint32_t m_colorAttachment{};
        uint32_t m_depthAttachment{};
        FramebufferSpecification m_specification;

    public:
        explicit OpenGLFramebuffer(const FramebufferSpecification& spec);
        ~OpenGLFramebuffer() override;

        void Invalidate();

        void bind() override;
        void unbind() override;

        void resize(uint32_t width, uint32_t height) override;

        [[nodiscard]] uint32_t getColorAttachmentRendererID() const override { return m_colorAttachment; }
        [[nodiscard]] const FramebufferSpecification& getSpecification() const override { return m_specification; }
    };
}
