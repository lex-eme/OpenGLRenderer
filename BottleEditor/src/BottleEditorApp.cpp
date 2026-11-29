#include <Bottleneck.h>
#include <Bottleneck/Core/EntryPoint.h>

#include "EditorLayer.h"

namespace Bottleneck {
    class BottleEditor final : public Application {
    public:
        BottleEditor()
            : Application("Bottle Editor") {
            //pushLayer(new TestLayer());
            pushLayer(new EditorLayer);
            getWindow().setVSync(false);
        }

        ~BottleEditor() override = default;
    };

    inline Application* Bottleneck::CreateApplication() {
        return new BottleEditor();
    }
}
