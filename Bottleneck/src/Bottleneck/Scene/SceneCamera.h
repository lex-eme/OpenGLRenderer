#pragma once

#include "Bottleneck/Renderer/Camera.h"

namespace Bottleneck {
    class SceneCamera final : public Camera {
        float m_orthographicSize = 10.0f;
        float m_orthographicNear = -1.0f;
        float m_orthographicFar = 1.0f;

        float m_aspectRatio = 0.0f;

    public:
        SceneCamera();
        ~SceneCamera() override = default;

        void setOrthographic(float size, float nearClip, float farClip);

        void setViewportSize(uint32_t width, uint32_t height);

        [[nodiscard]] float getOrthographicSize() const { return m_orthographicSize; }

        void setOrthographicSize(const float size) {
            m_orthographicSize = size;
            recalculateProjection();
        }

    private:
        void recalculateProjection();
    };
}
