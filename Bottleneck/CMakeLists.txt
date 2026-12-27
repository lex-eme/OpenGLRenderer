set(SOURCES
        src/glad.c
        src/pch.cpp
        src/pch.h
        src/Skybox.cpp
        src/Skybox.h
        src/Bottleneck.h
        src/Bottleneck/Event/Event.h
        src/Bottleneck/Event/ApplicationEvent.h
        src/Bottleneck/Event/KeyEvent.h
        src/Bottleneck/Event/MouseEvent.h
        src/Bottleneck/Core/KeyCodes.h
        src/Bottleneck/Core/MouseCodes.h
        src/Bottleneck/Core/Window.cpp
        src/Bottleneck/Core/Window.h
        src/Bottleneck/Core/Application.cpp
        src/Bottleneck/Core/Application.h
        src/Bottleneck/Core/Core.h
        src/Bottleneck/Core/EntryPoint.h
        src/Bottleneck/Core/Log.cpp
        src/Bottleneck/Core/Log.h
        src/Bottleneck/Core/Layer.cpp
        src/Bottleneck/Core/Layer.h
        src/Bottleneck/Core/LayerStack.cpp
        src/Bottleneck/Core/LayerStack.h
        src/Bottleneck/Core/Input.h
        src/Bottleneck/Core/Timestep.cpp
        src/Bottleneck/Core/Timestep.h
        src/Bottleneck/Core/Timer.h
        src/Bottleneck/Debug/Instrumentor.h
        src/Bottleneck/Imgui/ImGuiLayer.cpp
        src/Bottleneck/Imgui/ImGuiLayer.h
        src/Bottleneck/Utils/PlatformUtils.h
        src/Bottleneck/Math/Math.cpp
        src/Bottleneck/Math/Math.h
        src/Bottleneck/Scene/Scene.cpp
        src/Bottleneck/Scene/Scene.h
        src/Bottleneck/Scene/Components.h
        src/Bottleneck/Scene/Entity.cpp
        src/Bottleneck/Scene/Entity.h
        src/Bottleneck/Scene/SceneCamera.cpp
        src/Bottleneck/Scene/SceneCamera.h
        src/Bottleneck/Scene/SceneSerializer.cpp
        src/Bottleneck/Scene/SceneSerializer.h
        src/Bottleneck/Renderer/GraphicsContext.cpp
        src/Bottleneck/Renderer/GraphicsContext.h
        src/Bottleneck/Renderer/Shader.cpp
        src/Bottleneck/Renderer/Shader.h
        src/Bottleneck/Renderer/Buffer.cpp
        src/Bottleneck/Renderer/Buffer.h
        src/Bottleneck/Renderer/Renderer.cpp
        src/Bottleneck/Renderer/Renderer.h
        src/Bottleneck/Renderer/VertexArray.cpp
        src/Bottleneck/Renderer/VertexArray.h
        src/Bottleneck/Renderer/RendererAPI.cpp
        src/Bottleneck/Renderer/RendererAPI.h
        src/Bottleneck/Renderer/RenderCommand.cpp
        src/Bottleneck/Renderer/RenderCommand.h
        src/Bottleneck/Renderer/Texture.cpp
        src/Bottleneck/Renderer/Texture.h
        src/Bottleneck/Renderer/Renderer2D.cpp
        src/Bottleneck/Renderer/Renderer2D.h
        src/Bottleneck/Renderer/Framebuffer.cpp
        src/Bottleneck/Renderer/Framebuffer.h
        src/Bottleneck/Renderer/Camera.h
        src/Bottleneck/Renderer/EditorCamera.cpp
        src/Bottleneck/Renderer/EditorCamera.h
        src/Bottleneck/Renderer/UniformBuffer.cpp
        src/Bottleneck/Renderer/UniformBuffer.h
        src/Bottleneck/Renderer/Mesh.cpp
        src/Bottleneck/Renderer/Mesh.h
        src/Bottleneck/Renderer/Material.cpp
        src/Bottleneck/Renderer/Material.h
        src/Bottleneck/Renderer/MeshImporter.cpp
        src/Bottleneck/Renderer/MeshImporter.h
        src/Bottleneck/Renderer/MaterialSerializer.cpp
        src/Bottleneck/Renderer/MaterialSerializer.h
        src/Platform/OpenGL/OpenGLContext.cpp
        src/Platform/OpenGL/OpenGLContext.h
        src/Platform/OpenGL/OpenGLBuffer.cpp
        src/Platform/OpenGL/OpenGLBuffer.h
        src/Platform/OpenGL/OpenGLShader.cpp
        src/Platform/OpenGL/OpenGLShader.h
        src/Platform/OpenGL/OpenGLVertexArray.cpp
        src/Platform/OpenGL/OpenGLVertexArray.h
        src/Platform/OpenGL/OpenGLRendererAPI.cpp
        src/Platform/OpenGL/OpenGLRendererAPI.h
        src/Platform/OpenGL/OpenGLTexture.cpp
        src/Platform/OpenGL/OpenGLTexture.h
        src/Platform/OpenGL/OpenGLFramebuffer.cpp
        src/Platform/OpenGL/OpenGLFramebuffer.h
        src/Platform/OpenGL/OpenGLUniformBuffer.cpp
        src/Platform/OpenGL/OpenGLUniformBuffer.h
        src/Platform/OpenGL/OpenGLUtils.h
)

if (APPLE)
    list(APPEND SOURCES
            src/Platform/MacOS/MacInput.cpp
            src/Platform/MacOS/MacWindow.cpp
            src/Platform/MacOS/MacWindow.h
            src/Platform/MacOS/MacPlatformUtils.cpp
            src/Platform/MacOS/FileDialog.mm
            src/Platform/MacOS/FileDialog.h
    )
elseif (WIN32)
    list(APPEND SOURCES
            src/Platform/Windows/WindowsPlatformUtils.cpp
            src/Platform/Windows/WindowsWindow.cpp
            src/Platform/Windows/WindowsWindow.h
            src/Platform/Windows/WindowsInput.cpp
    )
endif ()

find_package(OpenGL REQUIRED)

if (WIN32 AND MINGW)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static")
endif ()

add_library(Bottleneck STATIC)
target_sources(Bottleneck PRIVATE ${SOURCES})

target_include_directories(Bottleneck PRIVATE ../dependencies ./src)
target_link_libraries(Bottleneck PRIVATE glm::glm assimp::assimp glfw imgui-glfw spdlog::spdlog EnTT::EnTT yaml-cpp)

if (APPLE)
    find_library(COCOA_LIBRARY Cocoa REQUIRED)
    find_library(UT_LIBRARY UniformTypeIdentifiers REQUIRED)
    target_link_libraries(Bottleneck PRIVATE OpenGL::GL ${COCOA_LIBRARY} ${UT_LIBRARY})
    target_compile_definitions(Bottleneck PRIVATE BN_PLATFORM_APPLE)
elseif (WIN32)
    target_compile_definitions(Bottleneck PRIVATE BN_PLATFORM_WINDOWS)
    target_link_libraries(Bottleneck PRIVATE opengl32)
endif ()