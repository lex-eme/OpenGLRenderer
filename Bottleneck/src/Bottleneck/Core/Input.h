#pragma once

#include <glm/glm.hpp>

#include "KeyCodes.h"

namespace Bottleneck {
    class Input {
    public:
        static bool IsKeyPressed(KeyCode keycode);

        static bool IsMouseButtonPressed(int button);
        static glm::vec2 GetMousePosition();
        static float GetMouseX();
        static float GetMouseY();
    };
}
