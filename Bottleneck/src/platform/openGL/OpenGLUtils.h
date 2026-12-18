#pragma once

#include <glad/glad.h>

#define ASSERT(x) if (!(x)) __debugbreak();

#define glCall(x) GLClearError();\
x;\
ASSERT(GLLogCall(#x, __FILE__, __LINE__))

static void GLClearError() {
    while (glGetError() != GL_NO_ERROR) {
    }
}

static bool GLLogCall(const char *function, const char *file, int line) {
    while (GLenum error = glGetError()) {
        BN_CORE_ERROR("OpenGL Error ({0}): {1} {2}:{3}", error, function, file, line);
        return false;
    }

    return true;
}
