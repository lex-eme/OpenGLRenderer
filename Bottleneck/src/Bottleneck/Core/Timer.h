#pragma once

#include <chrono>

namespace Bottleneck {
    class Timer {
        std::chrono::time_point<std::chrono::high_resolution_clock> m_start;

    public:
        Timer() {
            Reset();
        }

        void Reset() {
            m_start = std::chrono::high_resolution_clock::now();
        }

        float Elapsed() const {
            return std::chrono::duration_cast<std::chrono::nanoseconds>(
                       std::chrono::high_resolution_clock::now() - m_start).count() * 0.001f * 0.001f * 0.001f;
        }

        float ElapsedMillis() {
            return Elapsed() * 1000.0f;
        }
    };
}
