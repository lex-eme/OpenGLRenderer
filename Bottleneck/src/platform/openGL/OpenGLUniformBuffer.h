#pragma once

#include "Bottleneck/Renderer/UniformBuffer.h"

namespace Bottleneck {
    class OpenGLUniformBuffer final : public UniformBuffer {
        uint32_t m_rendererID = 0;
        uint32_t m_bindingPoint = 0;

    public:
        OpenGLUniformBuffer(uint32_t size, uint32_t binding);
        ~OpenGLUniformBuffer() override;

        uint32_t getBindingPoint() const override { return m_bindingPoint; }
        void setData(const void* data, uint32_t size, uint32_t offset) override;
    };
}
