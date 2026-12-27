#include "pch.h"

#include "Bottleneck/Core/Input.h"

#include "Bottleneck/Core/Application.h"
#include "GLFW/glfw3.h"

namespace Bottleneck {
    bool Input::IsKeyPressed(const KeyCode keycode) {
        auto* window = static_cast<GLFWwindow*>(Application::get().getWindow().getNativeWindow());
        const int state = glfwGetKey(window, keycode);
        return state == GLFW_PRESS;
    }

    bool Input::IsMouseButtonPressed(const int button) {
        auto* window = static_cast<GLFWwindow*>(Application::get().getWindow().getNativeWindow());
        const int state = glfwGetMouseButton(window, button);
        return state == GLFW_PRESS;
    }

    glm::vec2 Input::GetMousePosition() {
        auto* window = static_cast<GLFWwindow*>(Application::get().getWindow().getNativeWindow());
        double xPos, yPos;
        glfwGetCursorPos(window, &xPos, &yPos);
        return {static_cast<float>(xPos), static_cast<float>(yPos)};
    }

    float Input::GetMouseX() {
        return GetMousePosition().x;
    }

    float Input::GetMouseY() {
        return GetMousePosition().y;
    }
}
