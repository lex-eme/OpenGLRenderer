#pragma once
#include "Bottleneck/Renderer/Framebuffer.h"

namespace Bottleneck {
    class OpenGLFramebuffer final : public Framebuffer {
        uint32_t m_rendererID{};
        FramebufferSpecification m_specification;

        std::vector<FramebufferTextureSpecification> m_colorAttachmentSpecifications;
        FramebufferTextureSpecification m_depthAttachmentSpecification = FramebufferTextureFormat::None;

        std::vector<uint32_t> m_colorAttachments;
        uint32_t m_depthAttachment = 0;

    public:
        explicit OpenGLFramebuffer(const FramebufferSpecification& spec);
        ~OpenGLFramebuffer() override;

        void Invalidate();

        void bind() override;
        void unbind() override;

        void resize(uint32_t width, uint32_t height) override;
        int readPixel(uint32_t attachmentIndex, int x, int y) override;

        void blitFramebufferIn(const Ref<Framebuffer>& dst) override;
        void blitFramebufferInWindowFramebuffer() override;

        void clearAttachment(uint32_t attachmentIndex, int value) override;
        void bindColorAttachment(uint32_t attachmentIndex, uint32_t slot) override;
        void bindDepthAttachment(uint32_t slot) override;

        [[nodiscard]] uint32_t getRendererID() const override { return m_rendererID; }
        [[nodiscard]] uint32_t getColorAttachmentRendererID() const override { return m_colorAttachments[0]; }

        [[nodiscard]] uint32_t getColorAttachmentRendererID(const uint32_t index) const override {
            assert(index < m_colorAttachments.size());
            return m_colorAttachments[index];
        }

        [[nodiscard]] uint32_t getDepthAttachmentRendererID() const override { return m_depthAttachment; }

        [[nodiscard]] const FramebufferSpecification& getSpecification() const override { return m_specification; }
    };
}
