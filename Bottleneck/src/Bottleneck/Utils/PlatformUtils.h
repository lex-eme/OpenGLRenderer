#pragma once

#include <filesystem>

namespace Bottleneck {
    class Time {
    public:
        static float GetTime();
    };

    class FileDialogs {
    public:
        static std::filesystem::path OpenFile(const char* filter);
        static std::filesystem::path SaveFile(const char* filter);
    };
}
