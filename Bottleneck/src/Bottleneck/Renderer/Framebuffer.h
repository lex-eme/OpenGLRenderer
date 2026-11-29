#pragma once

#include "Bottleneck/Core/Core.h"

namespace Bottleneck {
    struct FramebufferSpecification {
        uint32_t Width{};
        uint32_t Height{};
        uint32_t Samples = 1;

        bool SwapChainTarget = false;
    };

    class Framebuffer {
    public:
        virtual ~Framebuffer() = default;

        virtual void bind() = 0;
        virtual void unbind() = 0;

        virtual void resize(uint32_t width, uint32_t height) = 0;

        [[nodiscard]] virtual uint32_t getColorAttachmentRendererID() const = 0;

        [[nodiscard]] virtual const FramebufferSpecification& getSpecification() const = 0;

        static Ref<Framebuffer> Create(const FramebufferSpecification& spec);
    };
}
