#include "pch.h"

#include "Application.h"

#include "Timestep.h"
#include "Bottleneck/Core/Core.h"
#include "GLFW/glfw3.h"

#include "Bottleneck/Imgui/ImGuiLayer.h"
#include "Bottleneck/Renderer/Renderer.h"
#include "Bottleneck/Utils/PlatformUtils.h"

namespace Bottleneck {
    Application* Application::s_instance = nullptr;

    Application::Application(const std::string& name, const ApplicationCommandLineArgs args)
        : m_commandLineArgs(args) {
        BN_PROFILE_FUNCTION();

        assert(s_instance == nullptr);
        s_instance = this;

        const WindowProps props(name, 1600, 900);
        m_window = Window::Create(props);
        m_window->setEventCallback(BN_BIND_EVENT_FN(Application::onEvent));

        Renderer::Init();

        m_imGuiLayer = new ImGuiLayer();
        pushOverlay(m_imGuiLayer);
    }

    Application::~Application() {
        BN_PROFILE_FUNCTION();

        Renderer::Shutdown();

        MaterialLibrary::Clear();
        TextureLibrary::Clear();
        ShaderLibrary::Clear();
    }

    void Application::run() {
        BN_PROFILE_FUNCTION();

        while (m_running) {
            BN_PROFILE_SCOPE("RunLoop");

            const float time = Time::GetTime();
            const Timestep timestep(time - m_lastFrameTime);
            m_lastFrameTime = time;

            if (!m_minimized) {
                {
                    BN_PROFILE_SCOPE("LayerStack OnUpdate");

                    for (Layer* layer: m_layerStack) {
                        layer->onUpdate(timestep);
                    }
                }

                m_imGuiLayer->begin(); {
                    BN_PROFILE_SCOPE("LayerStack onImGuiRender");

                    for (Layer* layer: m_layerStack) {
                        layer->onImGuiRender();
                    }
                }
                m_imGuiLayer->end();
            }


            m_window->onUpdate();
        }
    }

    void Application::onEvent(Event& event) {
        BN_PROFILE_FUNCTION();

        EventDispatcher dispatcher(event);
        dispatcher.dispatch<WindowCloseEvent>(BN_BIND_EVENT_FN(Application::onWindowClose));
        dispatcher.dispatch<WindowResizeEvent>(BN_BIND_EVENT_FN(Application::onWindowResize));

        for (auto it = m_layerStack.rbegin(); it != m_layerStack.rend(); it += 1) {
            if (event.handled) {
                break;
            }
            (*it)->onEvent(event);
        }
    }

    void Application::pushLayer(Layer* layer) {
        BN_PROFILE_FUNCTION();

        m_layerStack.pushLayer(layer);
        layer->onAttach();
    }

    void Application::pushOverlay(Layer* layer) {
        BN_PROFILE_FUNCTION();

        m_layerStack.pushOverlay(layer);
        layer->onAttach();
    }

    void Application::close() {
        m_running = false;
    }

    bool Application::onWindowClose(WindowCloseEvent& event) {
        close();
        return true;
    }

    bool Application::onWindowResize(const WindowResizeEvent& event) {
        BN_PROFILE_FUNCTION();

        if (event.getWidth() == 0 || event.getHeight() == 0) {
            m_minimized = true;
            return false;
        }

        m_minimized = false;
        Renderer::OnWindowResize(event.getWidth(), event.getHeight());

        return false;
    }
}
