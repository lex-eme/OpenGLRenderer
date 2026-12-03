#pragma once

#include "Bottleneck/Renderer/Camera.h"

namespace Bottleneck {
    class SceneCamera final : public Camera {
    public:
        enum class ProjectionType { Perspective = 0, Orthographic = 1 };

    private:
        ProjectionType m_projectionType = ProjectionType::Orthographic;

        float m_perspectiveFOV = glm::radians(45.0f);
        float m_perspectiveNear = 0.01f;
        float m_perspectiveFar = 1000.0f;

        float m_orthographicSize = 10.0f;
        float m_orthographicNear = -1.0f;
        float m_orthographicFar = 1.0f;

        float m_aspectRatio = 0.0f;

    public:
        SceneCamera();
        ~SceneCamera() override = default;

        void setOrthographic(float size, float nearClip, float farClip);
        void setPerspective(float verticalFOV, float nearClip, float farClip);

        void setViewportSize(uint32_t width, uint32_t height);

        [[nodiscard]] float getPerspectiveVerticalFOV() const { return m_perspectiveFOV; }

        void setPerspectiveVerticalFOV(const float verticalFov) {
            m_perspectiveFOV = verticalFov;
            recalculateProjection();
        }

        [[nodiscard]] float getPerspectiveNearClip() const { return m_perspectiveNear; }

        void setPerspectiveNearClip(const float nearClip) {
            m_perspectiveNear = nearClip;
            recalculateProjection();
        }

        [[nodiscard]] float getPerspectiveFarClip() const { return m_perspectiveFar; }

        void setPerspectiveFarClip(const float farClip) {
            m_perspectiveFar = farClip;
            recalculateProjection();
        }

        [[nodiscard]] float getOrthographicSize() const { return m_orthographicSize; }

        void setOrthographicSize(const float size) {
            m_orthographicSize = size;
            recalculateProjection();
        }

        [[nodiscard]] float getOrthographicNearClip() const { return m_orthographicNear; }

        void setOrthographicNearClip(const float nearClip) {
            m_orthographicNear = nearClip;
            recalculateProjection();
        }

        [[nodiscard]] float getOrthographicFarClip() const { return m_orthographicFar; }

        void setOrthographicFarClip(const float farClip) {
            m_orthographicFar = farClip;
            recalculateProjection();
        }

        [[nodiscard]] ProjectionType getProjectionType() const { return m_projectionType; }

        void setProjectionType(const ProjectionType type) {
            m_projectionType = type;
            recalculateProjection();
        }

    private:
        void recalculateProjection();
    };
}
