#pragma once
#include "Bottleneck/Core/Window.h"
#include "Bottleneck/Renderer/GraphicsContext.h"
#include "GLFW/glfw3.h"

namespace Bottleneck {
    class WindowsWindow final : public Window {
            struct WindowData {
                std::string title;
                unsigned int width, height;
                bool VSync;

                EventCallbackFn EventCallback;
            };

            GLFWwindow* m_window{};
            GraphicsContext* m_context{};
            WindowData m_data{};

        public:
            explicit WindowsWindow(const WindowProps& props);
            ~WindowsWindow() override;

            void onUpdate() override;

            [[nodiscard]] unsigned getWidth() const override {
                return m_data.width;
            }

            [[nodiscard]] unsigned getHeight() const override {
                return m_data.height;
            }

            void setEventCallback(const EventCallbackFn& callback) override;
            void setVSync(bool enabled) override;

            [[nodiscard]] bool isVSync() const override {
                return m_data.VSync;
            }

            [[nodiscard]] void* getNativeWindow() const override { return m_window; }

        private:
            void init(const WindowProps& props);
            void shutdown() const;
    };
}
