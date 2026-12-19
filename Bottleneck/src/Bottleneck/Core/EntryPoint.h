#pragma once
#include "Log.h"
#include "Bottleneck/Debug/Instrumentor.h"
#include "Application.h"

#ifdef BN_PLATFORM_WINDOWS
extern Bottleneck::Application* Bottleneck::CreateApplication(Bottleneck::ApplicationCommandLineArgs args);

int main(int argc, char** argv) {
    Bottleneck::Log::init();

    BN_PROFILE_BEGIN_SESSION("Startup", "BottleneckProfile-Startup.json");
    Bottleneck::Application* app = Bottleneck::CreateApplication({argc, argv});
    BN_PROFILE_END_SESSION();

    BN_PROFILE_BEGIN_SESSION("Runtime", "BottleneckProfile-Runtime.json");
    app->run();
    BN_PROFILE_END_SESSION();

    BN_PROFILE_BEGIN_SESSION("Shutdown", "BottleneckProfile-Shutdown.json");
    delete app;
    BN_PROFILE_END_SESSION();

    BN_CORE_INFO("Last line of main()");

    return 0;
}
#endif

#ifdef BN_PLATFORM_APPLE
extern Bottleneck::Application* Bottleneck::CreateApplication(ApplicationCommandLineArgs args);

int main(int argc, char** argv) {
    Bottleneck::Log::init();

    BN_PROFILE_BEGIN_SESSION("Startup", "BottleneckProfile-Startup.json");
    Bottleneck::Application* app = Bottleneck::CreateApplication({argc, argv});
    BN_PROFILE_END_SESSION();

    BN_PROFILE_BEGIN_SESSION("Runtime", "BottleneckProfile-Runtime.json");
    app->run();
    BN_PROFILE_END_SESSION();

    BN_PROFILE_BEGIN_SESSION("Shutdown", "BottleneckProfile-Shutdown.json");
    delete app;
    BN_PROFILE_END_SESSION();
}
#endif
