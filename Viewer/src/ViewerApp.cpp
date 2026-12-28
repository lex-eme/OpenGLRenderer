#include <Bottleneck.h>
#include <Bottleneck/Core/EntryPoint.h>

#include "SceneLayer.h"

class SceneViewerApp final : public Bottleneck::Application {
public:
    SceneViewerApp(const Bottleneck::ApplicationCommandLineArgs args)
        : Application("Scene Viewer", args) {
        pushLayer(new SceneLayer(getWindow().getFramebufferWidth(), getWindow().getFramebufferHeight()));
    }

    ~SceneViewerApp() override = default;
};

namespace Bottleneck {
    inline Application* CreateApplication(const ApplicationCommandLineArgs args) {
        return new SceneViewerApp(args);
    }
}
