#pragma once

#include <vector>

#include "Bottleneck/Core/Core.h"

namespace Bottleneck {
    enum class FramebufferTextureFormat : uint8_t {
        None = 0,

        // Color
        RGBA8,
        RED_INTEGER,

        // Depth/stencil
        DEPTH_TEXTURE,      // stored in a texture
        DEPTH24STENCIL8,    // stored in a renderbuffer

        // Defaults
        Depth = DEPTH24STENCIL8
    };

    struct FramebufferTextureSpecification {
        FramebufferTextureSpecification() = default;

        FramebufferTextureSpecification(const FramebufferTextureFormat format)
            : TextureFormat(format) {
        }

        FramebufferTextureFormat TextureFormat = FramebufferTextureFormat::None;
        // TODO: filtering/wrap
    };

    struct FramebufferAttachmentSpecification {
        FramebufferAttachmentSpecification() = default;

        FramebufferAttachmentSpecification(std::initializer_list<FramebufferTextureSpecification> attachments)
            : Attachments(attachments) {
        }

        std::vector<FramebufferTextureSpecification> Attachments;
    };


    struct FramebufferSpecification {
        uint32_t Width{};
        uint32_t Height{};
        FramebufferAttachmentSpecification Attachments;
        uint32_t Samples = 1;

        bool SwapChainTarget = false;
    };

    class Framebuffer {
    public:
        virtual ~Framebuffer() = default;

        virtual void bind() = 0;
        virtual void unbind() = 0;

        virtual void resize(uint32_t width, uint32_t height) = 0;
        virtual int readPixel(uint32_t attachmentIndex, int x, int y) = 0;

        virtual void blitFramebufferIn(const Ref<Framebuffer>& dst) = 0;
        virtual void blitFramebufferInWindowFramebuffer() = 0;

        virtual void clearAttachment(uint32_t attachmentIndex, int value) = 0;
        virtual void bindColorAttachment(uint32_t attachmentIndex, uint32_t slot) = 0;
        virtual void bindDepthAttachment(uint32_t slot) = 0;

        [[nodiscard]] virtual uint32_t getRendererID() const = 0;
        [[nodiscard]] virtual uint32_t getColorAttachmentRendererID() const = 0;
        [[nodiscard]] virtual uint32_t getColorAttachmentRendererID(uint32_t index) const = 0;
        [[nodiscard]] virtual uint32_t getDepthAttachmentRendererID() const = 0;

        [[nodiscard]] virtual const FramebufferSpecification& getSpecification() const = 0;

        static Ref<Framebuffer> Create(const FramebufferSpecification& spec);
    };
}
