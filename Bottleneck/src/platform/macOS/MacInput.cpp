#include "pch.h"

#include "Bottleneck/Core/Input.h"

#include "Bottleneck/Core/Application.h"
#include "GLFW/glfw3.h"

namespace Bottleneck {
    bool Input::IsKeyPressed(const KeyCode keycode) {
        const auto window = static_cast<GLFWwindow*>(Application::get().getWindow().getNativeWindow());
        const int state = glfwGetKey(window, keycode);
        return state == GLFW_PRESS;
    }

    bool Input::IsMouseButtonPressed(const int button) {
        const auto window = static_cast<GLFWwindow*>(Application::get().getWindow().getNativeWindow());
        const int state = glfwGetMouseButton(window, button);
        return state == GLFW_PRESS;
    }

    std::pair<float, float> Input::GetMousePosition() {
        const auto window = static_cast<GLFWwindow*>(Application::get().getWindow().getNativeWindow());
        double xPos, yPos;
        glfwGetCursorPos(window, &xPos, &yPos);
        return {static_cast<float>(xPos), static_cast<float>(yPos)};
    }

    float Input::GetMouseX() {
        auto [x, y] = GetMousePosition();
        return x;
    }

    float Input::GetMouseY() {
        auto [x, y] = GetMousePosition();
        return y;
    }
}
