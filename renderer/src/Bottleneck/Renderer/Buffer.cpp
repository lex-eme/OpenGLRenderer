#include "pch.h"

#include "Buffer.h"

#include "platform/openGL/OpenGLBuffer.h"
#include "Renderer.h"

namespace Bottleneck {
    Ref<VertexBuffer> VertexBuffer::Create(uint32_t size) {
        switch (Renderer::GetAPI()) {
            case RendererAPI::API::None:
                assert(false);
            case RendererAPI::API::OpenGL:
                return CreateRef<OpenGLVertexBuffer>(size);
        }

        assert(false);
    }

    Ref<VertexBuffer> VertexBuffer::Create(const float* vertices, const uint32_t size) {
        switch (Renderer::GetAPI()) {
            case RendererAPI::API::None:
                assert(false);
            case RendererAPI::API::OpenGL:
                return CreateRef<OpenGLVertexBuffer>(vertices, size);
        }

        assert(false);
    }

    Ref<IndexBuffer> IndexBuffer::Create(const uint32_t* indices, const uint32_t count) {
        switch (Renderer::GetAPI()) {
            case RendererAPI::API::None:
                assert(false);
            case RendererAPI::API::OpenGL:
                return CreateRef<OpenGLIndexBuffer>(indices, count);
        }

        assert(false);
    }
}
