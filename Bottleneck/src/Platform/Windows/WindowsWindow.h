#pragma once
#include "Bottleneck/Core/Window.h"
#include "Bottleneck/Renderer/GraphicsContext.h"
#include "GLFW/glfw3.h"

namespace Bottleneck {
    class WindowsWindow final : public Window {
        struct WindowData {
            std::string Title;
            uint32_t Width, Height;
            uint32_t FramebufferWidth, FramebufferHeight;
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

        [[nodiscard]] uint32_t getWidth() const override { return m_data.Width; }
        [[nodiscard]] uint32_t getHeight() const override { return m_data.Height; }
        [[nodiscard]] uint32_t getFramebufferWidth() const override { return m_data.FramebufferWidth; }
        [[nodiscard]] uint32_t getFramebufferHeight() const override { return m_data.FramebufferHeight; }

        void setEventCallback(const EventCallbackFn& callback) override;

        void setVSync(bool enabled) override;

        [[nodiscard]] bool isVSync() const override {
            return m_data.VSync;
        }

        [[nodiscard]] void* getNativeWindow() const override { return m_window; }

    private:
        void init(const WindowProps &props);

        void shutdown() const;

    public:
    };
}
