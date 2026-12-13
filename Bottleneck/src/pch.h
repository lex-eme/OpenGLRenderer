#pragma once

#include <glad/glad.h>

#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks-inl.h>

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.inl>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/matrix_clip_space.hpp>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <imgui/imgui.h>

#include <iostream>
#include <string>
#include <ranges>
#include <sstream>
#include <fstream>
#include <format>
#include <memory>
#include <map>
#include <unordered_map>
#include <set>
#include <unordered_set>
#include <stack>
#include <deque>
#include <array>
#include <vector>
#include <array>
#include <filesystem>

#include "Bottleneck/Core/Log.h"

#include "Bottleneck/Debug/Instrumentor.h"

static bool checkOpenGLError() {
    bool foundError = false;
    int glErr = glGetError();
    while (glErr != GL_NO_ERROR) {
        BN_CORE_ERROR("OpenGL error: {0}", glErr);
        foundError = true;
        glErr = glGetError();
    }
    return foundError;
}

#ifdef BN_PLATFORM_WINDOWS
#include <Windows.h>
#elif BN_PLATFORM_APPLE
#else
#error Only Windows and MacOS supported
#endif