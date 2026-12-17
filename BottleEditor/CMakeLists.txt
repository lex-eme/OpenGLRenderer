add_executable(BottleEditor
        src/BottleEditorApp.cpp
        src/EditorLayer.cpp
        src/EditorLayer.h
        src/Panels/SceneHierarchyPanel.cpp
        src/Panels/SceneHierarchyPanel.h
        src/Panels/ContentBrowserPanel.cpp
        src/Panels/ContentBrowserPanel.h
        src/Panels/MaterialPanel.cpp
        src/Panels/MaterialPanel.h)

target_link_libraries(BottleEditor PRIVATE Bottleneck spdlog::spdlog glm::glm imgui-glfw EnTT::EnTT)
target_include_directories(BottleEditor PRIVATE ../Bottleneck/src ../dependencies)

if (APPLE)
    target_compile_definitions(BottleEditor PRIVATE BN_PLATFORM_APPLE)
elseif (WIN32)
    target_compile_definitions(BottleEditor PRIVATE BN_PLATFORM_WINDOWS)
endif ()