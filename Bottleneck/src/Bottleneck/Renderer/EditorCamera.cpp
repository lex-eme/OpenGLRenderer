#include "pch.h"

#include "EditorCamera.h"

#include "Bottleneck/Core/Input.h"
#include "Bottleneck/Core/KeyCodes.h"
#include "Bottleneck/Core/MouseCodes.h"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/quaternion.hpp>

namespace Bottleneck {
    EditorCamera::EditorCamera(const float fov, const float aspectRatio, const float nearClip, const float farClip)
        : Camera(glm::perspective(glm::radians(fov), aspectRatio, nearClip, farClip)), m_FOV(fov),
          m_aspectRatio(aspectRatio), m_nearClip(nearClip), m_farClip(farClip) {
        updateView();
    }

    void EditorCamera::updateProjection() {
        m_aspectRatio = m_viewportWidth / m_viewportHeight;
        m_Projection = glm::perspective(glm::radians(m_FOV), m_aspectRatio, m_nearClip, m_farClip);
    }

    void EditorCamera::updateView() {
        // m_Yaw = m_Pitch = 0.0f; // Lock the camera's rotation
        m_position = calculatePosition();

        const glm::quat orientation = getOrientation();
        m_viewMatrix = glm::translate(glm::mat4(1.0f), m_position) * glm::toMat4(orientation);
        m_viewMatrix = glm::inverse(m_viewMatrix);
    }

    std::pair<float, float> EditorCamera::panSpeed() const {
        const float x = (std::min)(m_viewportWidth / 1000.0f, 2.4f); // max = 2.4f
        float xFactor = 0.0366f * (x * x) - 0.1778f * x + 0.3021f;

        const float y = (std::min)(m_viewportHeight / 1000.0f, 2.4f); // max = 2.4f
        float yFactor = 0.0366f * (y * y) - 0.1778f * y + 0.3021f;

        return {xFactor, yFactor};
    }

    float EditorCamera::rotationSpeed() const {
        return 0.8f;
    }

    float EditorCamera::zoomSpeed() const {
        float distance = m_distance * 0.2f;
        distance = (std::max)(distance, 0.0f);
        float speed = distance * distance;
        speed = (std::min)(speed, 100.0f); // max speed = 100
        return speed;
    }

    void EditorCamera::onUpdate(Timestep timestep) {
        if (Input::IsKeyPressed(Key::LeftAlt)) {
            const glm::vec2& mouse{Input::GetMouseX(), Input::GetMouseY()};
            glm::vec2 delta = (mouse - m_initialMousePosition) * 0.003f;
            m_initialMousePosition = mouse;

            if (Input::IsMouseButtonPressed(Mouse::ButtonMiddle))
                mousePan(delta);
            else if (Input::IsMouseButtonPressed(Mouse::ButtonLeft))
                mouseRotate(delta);
            else if (Input::IsMouseButtonPressed(Mouse::ButtonRight))
                mouseZoom(delta.y);
        }

        updateView();
    }

    void EditorCamera::onEvent(Event& e) {
        EventDispatcher dispatcher(e);
        dispatcher.dispatch<MouseScrolledEvent>(BN_BIND_EVENT_FN(EditorCamera::onMouseScroll));
    }

    bool EditorCamera::onMouseScroll(const MouseScrolledEvent& event) {
        const float delta = event.getYOffset() * 0.1f;
        mouseZoom(delta);
        updateView();
        return false;
    }

    void EditorCamera::mousePan(const glm::vec2& delta) {
        auto [xSpeed, ySpeed] = panSpeed();
        m_focalPoint += -getRightDirection() * delta.x * xSpeed * m_distance;
        m_focalPoint += getUpDirection() * delta.y * ySpeed * m_distance;
    }

    void EditorCamera::mouseRotate(const glm::vec2& delta) {
        float yawSign = getUpDirection().y < 0 ? -1.0f : 1.0f;
        m_yaw += yawSign * delta.x * rotationSpeed();
        m_pitch += delta.y * rotationSpeed();
    }

    void EditorCamera::mouseZoom(float delta) {
        m_distance -= delta * zoomSpeed();
        if (m_distance < 1.0f) {
            m_focalPoint += getForwardDirection();
            m_distance = 1.0f;
        }
    }

    glm::vec3 EditorCamera::getUpDirection() const {
        return glm::rotate(getOrientation(), glm::vec3(0.0f, 1.0f, 0.0f));
    }

    glm::vec3 EditorCamera::getRightDirection() const {
        return glm::rotate(getOrientation(), glm::vec3(1.0f, 0.0f, 0.0f));
    }

    glm::vec3 EditorCamera::getForwardDirection() const {
        return glm::rotate(getOrientation(), glm::vec3(0.0f, 0.0f, -1.0f));
    }

    glm::vec3 EditorCamera::calculatePosition() const {
        return m_focalPoint - getForwardDirection() * m_distance;
    }

    glm::quat EditorCamera::getOrientation() const {
        return {glm::vec3(-m_pitch, -m_yaw, 0.0f)};
    }
}
