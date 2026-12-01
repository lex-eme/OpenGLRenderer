add_executable(Sandbox
        Sandbox.cpp
        TestLayer.cpp
        TestLayer.h
        Sandbox2D.cpp
        Sandbox2D.h
        Sandbox.cpp)

target_link_libraries(Sandbox PRIVATE Bottleneck spdlog::spdlog glm::glm imgui-glfw EnTT::EnTT)
target_include_directories(Sandbox PRIVATE ../Bottleneck/src)

if (APPLE)
    target_compile_definitions(Sandbox PRIVATE BN_PLATFORM_APPLE)
elseif (WIN32)
    target_compile_definitions(Sandbox PRIVATE BN_PLATFORM_WINDOWS)
endif ()