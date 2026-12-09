#include <Bottleneck.h>
#include <Bottleneck/Core/EntryPoint.h>

#include "EditorLayer.h"

namespace Bottleneck {
    class BottleEditor final : public Application {
    public:
        BottleEditor(const ApplicationCommandLineArgs args)
            : Application("Bottle Editor", args) {
            pushLayer(new EditorLayer);
            //getWindow().setVSync(false);
        }

        ~BottleEditor() override = default;
    };

    inline Application* CreateApplication(const ApplicationCommandLineArgs args) {
        return new BottleEditor(args);
    }
}
