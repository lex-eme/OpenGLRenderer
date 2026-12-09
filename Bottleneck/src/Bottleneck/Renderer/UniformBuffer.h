#pragma once

#include "Bottleneck/Core/Core.h"


namespace Bottleneck {
    class UniformBuffer {
    public:
        virtual ~UniformBuffer() = default;

        virtual uint32_t getBindingPoint() const = 0;
        virtual void setData(const void* data, uint32_t size, uint32_t offset) = 0;

        static Ref<UniformBuffer> Create(uint32_t size, uint32_t binding);
    };
}
