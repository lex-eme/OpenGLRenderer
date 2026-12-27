#pragma once

#include <glad/glad.h>

#include "Bottleneck/Core/Log.h"

// AI generated I mostly don't understand this
#if defined(__cpp_lib_debugging) && __cpp_lib_debugging >= 202311L
    #include <debugging>
    #define DEBUG_BREAK() std::breakpoint()
#elif defined(_MSC_VER)
    #include <intrin.h>
    #define DEBUG_BREAK() __debugbreak()
#elif defined(__has_builtin)
    #if __has_builtin(__builtin_debugtrap)
        #define DEBUG_BREAK() __builtin_debugtrap()
    #endif
#endif

// AI generated I mostly don't understand this
#ifndef DEBUG_BREAK
    #if defined(__i386__) || defined(__x86_64__)
        #define DEBUG_BREAK() __asm__ volatile("int3")
    #elif defined(__aarch64__)
        #define DEBUG_BREAK() __asm__ volatile(".inst 0xd4200000")
    #elif defined(__arm__)
        #define DEBUG_BREAK() __asm__ volatile(".inst 0xe7f001f0")
    #elif defined(__unix__) || defined(__APPLE__)
        #include <csignal>
        #define DEBUG_BREAK() std::raise(SIGTRAP)
    #else
        #define DEBUG_BREAK() __builtin_trap()
    #endif
#endif

#define GL_DEBUG 1

#if GL_DEBUG
    #define GL_ASSERT(x) \
    do { \
    if (!(x)) { \
    DEBUG_BREAK(); \
    } \
    } while (false)
#else
    #define GL_ASSERT(x) ((void)x)
#endif

#define glCall(x) GLClearError();\
x;\
GL_ASSERT(GLLogCall(#x, __FILE__, __LINE__))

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
