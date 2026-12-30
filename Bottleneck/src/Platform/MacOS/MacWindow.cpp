#include "pch.h"

#include "MacWindow.h"

#include "Bottleneck/Core/Core.h"
#include "Bottleneck/Event/ApplicationEvent.h"
#include "Bottleneck/Event/KeyEvent.h"
#include "Bottleneck/Event/MouseEvent.h"
#include "Platform/OpenGL/OpenGLContext.h"

static uint8_t s_GLFWWindowCount = 0;

static void GLFWErrorCallback(const int error, const char* description) {
    BN_CORE_ERROR("GLFW Error ({0}): {1}", error, description);
}

namespace Bottleneck {
    Scope<Window> Window::Create(const WindowProps& props) {
        return CreateScope<MacWindow>(props);
    }

    MacWindow::MacWindow(const WindowProps& props) {
        BN_PROFILE_FUNCTION();

        init(props);
    }

    MacWindow::~MacWindow() {
        BN_PROFILE_FUNCTION();

        shutdown();
    }

    void MacWindow::onUpdate() {
        BN_PROFILE_FUNCTION();

        m_context->swapBuffers();
        glfwPollEvents();
    }

    void MacWindow::setEventCallback(const EventCallbackFn& callback) {
        m_data.EventCallback = callback;
    }

    void MacWindow::setVSync(const bool enabled) {
        BN_PROFILE_FUNCTION();

        if (enabled) {
            glfwSwapInterval(1);
        } else {
            glfwSwapInterval(0);
        }
        m_data.VSync = enabled;
    }

    void MacWindow::init(const WindowProps& props) {
        BN_CORE_INFO("Initialization of MacOS window");
        BN_PROFILE_FUNCTION();

        m_data.Title = props.title;
        m_data.Width = props.width;
        m_data.Height = props.height;

        if (s_GLFWWindowCount == 0) {
            BN_PROFILE_SCOPE("glfwInit");

            const int success = glfwInit();
            assert(success);
            glfwSetErrorCallback(GLFWErrorCallback);
        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // Apple only (MacWindow)
        glfwWindowHintString(GLFW_COCOA_FRAME_NAME, props.title.c_str());

        {
            BN_PROFILE_SCOPE("glfwCreateWindow");

            m_window = glfwCreateWindow(static_cast<int>(props.width), static_cast<int>(props.height),
                                        m_data.Title.c_str(),
                                        nullptr, nullptr);
        }

        if (m_window == nullptr) {
            BN_CORE_ERROR("Failed to create GLFW window");
            glfwTerminate();
            assert(0);
        }

        int framebufferWidth, framebufferHeight;
        glfwGetFramebufferSize(m_window, &framebufferWidth, &framebufferHeight);

        m_data.FramebufferWidth = framebufferWidth;
        m_data.FramebufferHeight = framebufferHeight;

        m_context = new OpenGLContext(m_window);
        m_context->init();

        s_GLFWWindowCount += 1;
        glfwSetWindowUserPointer(m_window, &m_data);
        setVSync(true);

        glfwSetWindowFocusCallback(m_window, [](GLFWwindow* window, int focused) {
            BN_CORE_INFO("Window has focus {0}", focused);

            const WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));
            WindowFocusEvent event(focused == 1);
            data.EventCallback(event);
        });

        glfwSetFramebufferSizeCallback(m_window, [](GLFWwindow* window, const int width, const int height) {
            WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));
            data.FramebufferWidth = width;
            data.FramebufferHeight = height;

            WindowFramebufferResizeEvent event(width, height);
            data.EventCallback(event);
        });

        glfwSetWindowSizeCallback(m_window, [](GLFWwindow* window, const int width, const int height) {
            WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));
            data.Width = width;
            data.Height = height;

            WindowResizeEvent event(width, height);
            data.EventCallback(event);
        });

        glfwSetMonitorCallback([](GLFWmonitor* monitor, const int event) {
            // TODO: test on Windows
            switch (event) {
                case GLFW_CONNECTED:
                    BN_INFO("Monitor connected");
                    break;
                case GLFW_DISCONNECTED:
                    BN_INFO("Monitor disconnected");
                    break;
            }
        });

        glfwSetWindowContentScaleCallback(m_window, [](GLFWwindow* window, float xscale, float yscale) {
            // TODO: test on Windows
            BN_CORE_INFO("New content scale: {0}, {1}", xscale, yscale);
        });

        glfwSetWindowCloseCallback(m_window, [](GLFWwindow* window) {
            const WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));
            WindowCloseEvent event;
            data.EventCallback(event);
        });

        glfwSetKeyCallback(m_window, [](GLFWwindow* window, const int key, int scancode, int action, int mods) {
            const WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));

            switch (action) {
                case GLFW_PRESS: {
                    KeyPressedEvent event(key);
                    data.EventCallback(event);
                    break;
                }
                case GLFW_RELEASE: {
                    KeyReleasedEvent event(key);
                    data.EventCallback(event);
                    break;
                }
                case GLFW_REPEAT: {
                    break;
                }
                default: break;
            }
        });

        glfwSetMouseButtonCallback(m_window, [](GLFWwindow* window, int button, int action, int mods) {
            const WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));

            switch (action) {
                case GLFW_PRESS: {
                    MouseButtonPressedEvent event(button);
                    data.EventCallback(event);
                    break;
                }
                case GLFW_RELEASE: {
                    MouseButtonReleasedEvent event(button);
                    data.EventCallback(event);
                    break;
                }
                default: break;
            }
        });

        glfwSetScrollCallback(m_window, [](GLFWwindow* window, const double xOffset, const double yOffset) {
            const WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));

            MouseScrolledEvent event(static_cast<float>(xOffset), static_cast<float>(yOffset));
            data.EventCallback(event);
        });

        glfwSetCursorPosCallback(m_window, [](GLFWwindow* window, const double xPos, const double yPos) {
            const WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));

            MouseMovedEvent event(static_cast<float>(xPos), static_cast<float>(yPos));
            data.EventCallback(event);
        });
    }

    void MacWindow::shutdown() const {
        BN_PROFILE_FUNCTION();

        glfwDestroyWindow(m_window);
        s_GLFWWindowCount -= 1;

        if (s_GLFWWindowCount == 0) {
            glfwTerminate();
        }
    }
}
