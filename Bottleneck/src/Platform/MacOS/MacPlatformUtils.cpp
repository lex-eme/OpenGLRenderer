#ifdef BN_PLATFORM_APPLE

#include "pch.h"
#include "Bottleneck/Utils/PlatformUtils.h"

#include "FileDialog.h"
#include "GLFW/glfw3.h"

namespace Bottleneck {
    float Time::GetTime() {
        return glfwGetTime();
    }

    std::filesystem::path FileDialogs::OpenFile(const char* filter) {
        return openMacFileDialog();
    }

    std::filesystem::path FileDialogs::SaveFile(const char* filter) {
        return saveMacFileDialog();
    }
}

#endif
