#include "pch.h"

#include "UniformBuffer.h"

#include "Renderer.h"
#include "platform/openGL/OpenGLUniformBuffer.h"

namespace Bottleneck {
    Ref<UniformBuffer> UniformBuffer::Create(uint32_t size, uint32_t binding) {
        switch (Renderer::GetAPI()) {
            case RendererAPI::API::None:
                assert(false);
                return nullptr;
            case RendererAPI::API::OpenGL:
                return CreateRef<OpenGLUniformBuffer>(size, binding);
        }

        assert(false);
        return nullptr;
    }
}
