#include "pch.h"

#include "Framebuffer.h"

#include "Renderer.h"
#include "platform/openGL/OpenGLFramebuffer.h"

namespace Bottleneck {
    Ref<Framebuffer> Framebuffer::Create(const FramebufferSpecification& spec) {
        switch (Renderer::GetAPI()) {
            case RendererAPI::API::None:
                assert(false);
                return nullptr;
            case RendererAPI::API::OpenGL:
                return std::make_shared<OpenGLFramebuffer>(spec);
        }

        assert(false);
        return nullptr;
    }
}
