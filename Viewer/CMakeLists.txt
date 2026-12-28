add_executable(SceneViewer
        src/ViewerApp.cpp
        src/SceneLayer.cpp
        src/SceneLayer.h)

target_link_libraries(SceneViewer PRIVATE Bottleneck spdlog::spdlog glm::glm imgui-glfw EnTT::EnTT)
target_include_directories(SceneViewer PRIVATE ../Bottleneck/src ../dependencies)

if (APPLE)
    target_compile_definitions(SceneViewer PRIVATE BN_PLATFORM_APPLE)
elseif (WIN32)
    target_compile_definitions(SceneViewer PRIVATE BN_PLATFORM_WINDOWS)
endif ()