#pragma once
#include "Camera.h"

#include "Bottleneck/Core/Timestep.h"
#include "Bottleneck/Event/Event.h"
#include "Bottleneck/Event/MouseEvent.h"

namespace Bottleneck {
    class EditorCamera final : public Camera {
        float m_FOV = 45.0f, m_aspectRatio = 1.778f, m_nearClip = 0.1f, m_farClip = 1000.0f;

        glm::mat4 m_viewMatrix{};
        glm::vec3 m_position = {0.0f, 0.0f, 0.0f};
        glm::vec3 m_focalPoint = {0.0f, 0.0f, 0.0f};

        glm::vec2 m_initialMousePosition = {0.0f, 0.0f};

        float m_distance = 10.0f;
        float m_pitch = 0.0f, m_yaw = 0.0f;

        float m_viewportWidth = 1280, m_viewportHeight = 720;

    public:
        EditorCamera() = default;
        EditorCamera(float fov, float aspectRatio, float nearClip, float farClip);

        void onUpdate(Timestep timestep);
        void onEvent(Event& e);

        float getDistance() const { return m_distance; }
        void setDistance(const float distance) { m_distance = distance; }

        void setViewportSize(const float width, const float height) {
            m_viewportWidth = width;
            m_viewportHeight = height;
            updateProjection();
        }

        const glm::mat4& getViewMatrix() const { return m_viewMatrix; }
        glm::mat4 getViewProjection() const { return m_Projection * m_viewMatrix; }

        glm::vec3 getUpDirection() const;
        glm::vec3 getRightDirection() const;
        glm::vec3 getForwardDirection() const;
        const glm::vec3& getPosition() const { return m_position; }
        glm::quat getOrientation() const;

        float getPitch() const { return m_pitch; }
        float getYaw() const { return m_yaw; }

        void setFocusPoint(const glm::vec3 position) {
            m_focalPoint = position;
            m_distance = 10.0f;
        }

    private:
        void updateProjection();
        void updateView();

        bool onMouseScroll(const MouseScrolledEvent& event);

        void mousePan(const glm::vec2& delta);
        void mouseRotate(const glm::vec2& delta);
        void mouseZoom(float delta);

        glm::vec3 calculatePosition() const;

        std::pair<float, float> panSpeed() const;
        float rotationSpeed() const;
        float zoomSpeed() const;
    };
}
