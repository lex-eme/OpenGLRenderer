#include "pch.h"

#include "SceneCamera.h"

namespace Bottleneck {
    SceneCamera::SceneCamera() {
        recalculateProjection();
    }

    void SceneCamera::setOrthographic(const float size, const float nearClip, const float farClip) {
        BN_PROFILE_FUNCTION();

        m_projectionType = ProjectionType::Orthographic;
        m_orthographicSize = size;
        m_orthographicNear = nearClip;
        m_orthographicFar = farClip;
        recalculateProjection();
    }

    void SceneCamera::setPerspective(const float verticalFOV, const float nearClip, const float farClip) {
        BN_PROFILE_FUNCTION();

        m_projectionType = ProjectionType::Perspective;
        m_perspectiveFOV = verticalFOV;
        m_perspectiveNear = nearClip;
        m_perspectiveFar = farClip;
        recalculateProjection();
    }

    void SceneCamera::setViewportSize(const uint32_t width, const uint32_t height) {
        assert(width > 0 && height > 0);
        BN_PROFILE_FUNCTION();

        m_aspectRatio = static_cast<float>(width) / static_cast<float>(height);
        recalculateProjection();
    }

    void SceneCamera::recalculateProjection() {
        BN_PROFILE_FUNCTION();

        if (m_projectionType == ProjectionType::Perspective) {
            m_Projection = glm::perspective(m_perspectiveFOV, m_aspectRatio, m_perspectiveNear, m_perspectiveFar);
        } else {
            const float orthoLeft = -m_orthographicSize * m_aspectRatio * 0.5f;
            const float orthoRight = m_orthographicSize * m_aspectRatio * 0.5f;
            const float orthoBottom = -m_orthographicSize * 0.5f;
            const float orthoTop = m_orthographicSize * 0.5f;

            m_Projection = glm::ortho(orthoLeft, orthoRight, orthoBottom, orthoTop, m_orthographicNear,
                                      m_orthographicFar);
        }
    }
}
