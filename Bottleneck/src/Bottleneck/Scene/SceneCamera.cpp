#include "pch.h"

#include "SceneCamera.h"

namespace Bottleneck {
    SceneCamera::SceneCamera() {
        recalculateProjection();
    }

    void SceneCamera::setOrthographic(const float size, const float nearClip, const float farClip) {
        m_orthographicSize = size;
        m_orthographicNear = nearClip;
        m_orthographicFar = farClip;
        recalculateProjection();
    }

    void SceneCamera::setViewportSize(const uint32_t width, const uint32_t height) {
        m_aspectRatio = static_cast<float>(width) / static_cast<float>(height);
        recalculateProjection();
    }

    void SceneCamera::recalculateProjection() {
        float orthoLeft = -m_orthographicSize * m_aspectRatio * 0.5f;
        float orthoRight = m_orthographicSize * m_aspectRatio * 0.5f;
        float orthoBottom = -m_orthographicSize * 0.5f;
        float orthoTop = m_orthographicSize * 0.5f;

        m_Projection = glm::ortho(orthoLeft, orthoRight, orthoBottom, orthoTop, m_orthographicNear, m_orthographicFar);
    }
}
