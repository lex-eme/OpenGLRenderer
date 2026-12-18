set(SOURCES
        src/main.cpp
        src/glad.c
        src/shader/ShaderProgram.cpp
        src/shader/ShaderProgram.h
        src/Transform.cpp
        src/Transform.h
        src/mesh/Mesh.cpp
        src/mesh/Mesh.h
        src/Model.cpp
        src/Model.h
        src/Image.cpp
        src/Image.h
        src/Texture.cpp
        src/Texture.h
        src/Camera.cpp
        src/Camera.h
        src/scene/Scene.cpp
        src/scene/Scene.h
        src/Sampler.cpp
        src/Sampler.h
        src/light/Light.cpp
        src/light/Light.h
        src/light/DirectionalLight.cpp
        src/light/DirectionalLight.h
        src/light/PointLight.cpp
        src/light/PointLight.h
        src/shader/LitShader.cpp
        src/shader/LitShader.h
        src/light/SpotLight.cpp
        src/light/SpotLight.h
        src/AssetManager.cpp
        src/AssetManager.h
        src/material/Material.cpp
        src/material/Material.h
        src/UniformBufferObject.cpp
        src/UniformBufferObject.h
        src/material/UnlitMaterial.cpp
        src/material/UnlitMaterial.h
        src/material/ColorMaterial.cpp
        src/material/ColorMaterial.h
        src/material/BatteryMaterial.cpp
        src/material/BatteryMaterial.h
        src/ImGuiUtils.cpp
        src/ImGuiUtils.h
        src/FrameBuffer.cpp
        src/FrameBuffer.h
        src/mesh/Grid.cpp
        src/mesh/Grid.h
        src/material/GridMaterial.cpp
        src/material/GridMaterial.h
        src/pch.cpp
        src/pch.h
        src/scene/SceneTree.cpp
        src/scene/SceneTree.h
        src/Skybox.cpp
        src/Skybox.h
        src/Bottleneck/event/Event.h
        src/Bottleneck/event/ApplicationEvent.h
        src/Bottleneck/event/KeyEvent.h
        src/Bottleneck/core/KeyCodes.h
        src/Bottleneck/core/MouseCodes.h
        src/Bottleneck/event/MouseEvent.h
        src/Bottleneck/core/Window.cpp
        src/Bottleneck/core/Window.h
        src/Bottleneck/core/Application.cpp
        src/Bottleneck/core/Application.h
        src/Bottleneck/core/Core.h
        src/Bottleneck.h
        src/Bottleneck/core/EntryPoint.h
        src/Bottleneck/core/Log.cpp
        src/Bottleneck/core/Log.h
        src/Bottleneck/core/Layer.cpp
        src/Bottleneck/core/Layer.h
        src/Bottleneck/core/LayerStack.cpp
        src/Bottleneck/core/LayerStack.h
        src/Bottleneck/imgui/ImGuiLayer.cpp
        src/Bottleneck/imgui/ImGuiLayer.h
        src/Bottleneck/core/Input.h
        src/Bottleneck/Renderer/GraphicsContext.cpp
        src/Bottleneck/Renderer/GraphicsContext.h
        src/platform/openGL/OpenGLContext.cpp
        src/platform/openGL/OpenGLContext.h
        src/Bottleneck/Renderer/Shader.cpp
        src/Bottleneck/Renderer/Shader.h
        src/Bottleneck/Renderer/Buffer.cpp
        src/Bottleneck/Renderer/Buffer.h
        src/platform/openGL/OpenGLBuffer.cpp
        src/platform/openGL/OpenGLBuffer.h
        src/Bottleneck/Renderer/Renderer.cpp
        src/Bottleneck/Renderer/Renderer.h
        src/platform/openGL/OpenGLShader.cpp
        src/platform/openGL/OpenGLShader.h
        src/Bottleneck/Renderer/VertexArray.cpp
        src/Bottleneck/Renderer/VertexArray.h
        src/platform/openGL/OpenGLVertexArray.cpp
        src/platform/openGL/OpenGLVertexArray.h
        src/Bottleneck/Renderer/RendererAPI.cpp
        src/Bottleneck/Renderer/RendererAPI.h
        src/Bottleneck/Renderer/RenderCommand.cpp
        src/Bottleneck/Renderer/RenderCommand.h
        src/platform/openGL/OpenGLRendererAPI.cpp
        src/platform/openGL/OpenGLRendererAPI.h
        src/Bottleneck/core/Timestep.cpp
        src/Bottleneck/core/Timestep.h
        src/Bottleneck/Renderer/Texture.cpp
        src/Bottleneck/Renderer/Texture.h
        src/platform/openGL/OpenGLTexture.cpp
        src/platform/openGL/OpenGLTexture.h
        src/Bottleneck/Renderer/Renderer2D.cpp
        src/Bottleneck/Renderer/Renderer2D.h
        src/Bottleneck/Debug/Instrumentor.h
        src/Bottleneck/Renderer/Framebuffer.cpp
        src/Bottleneck/Renderer/Framebuffer.h
        src/platform/openGL/OpenGLFramebuffer.cpp
        src/platform/openGL/OpenGLFramebuffer.h
        src/Bottleneck/Scene/Scene.cpp
        src/Bottleneck/Scene/Scene.h
        src/Bottleneck/Scene/Components.h
        src/Bottleneck/Scene/Entity.cpp
        src/Bottleneck/Scene/Entity.h
        src/Bottleneck/Renderer/Camera.h
        src/Bottleneck/Scene/SceneCamera.cpp
        src/Bottleneck/Scene/SceneCamera.h
        src/Bottleneck/Scene/SceneSerializer.cpp
        src/Bottleneck/Scene/SceneSerializer.h
        src/Bottleneck/Utils/PlatformUtils.h
        src/Bottleneck/Math/Math.cpp
        src/Bottleneck/Math/Math.h
        src/Bottleneck/Renderer/EditorCamera.cpp
        src/Bottleneck/Renderer/EditorCamera.h
        src/Bottleneck/Renderer/UniformBuffer.cpp
        src/Bottleneck/Renderer/UniformBuffer.h
        src/platform/openGL/OpenGLUniformBuffer.cpp
        src/platform/openGL/OpenGLUniformBuffer.h
        src/Bottleneck/Core/Timer.h
        src/Bottleneck/Renderer/Mesh.cpp
        src/Bottleneck/Renderer/Mesh.h
        src/Bottleneck/Renderer/Material.cpp
        src/Bottleneck/Renderer/Material.h
        src/Bottleneck/Renderer/MeshImporter.cpp
        src/Bottleneck/Renderer/MeshImporter.h
        src/Bottleneck/Renderer/MaterialSerializer.cpp
        src/Bottleneck/Renderer/MaterialSerializer.h
        src/platform/openGL/OpenGLUtils.h
)

if (APPLE)
    list(APPEND SOURCES
            src/platform/macOS/MacInput.cpp
            src/platform/macOS/MacWindow.cpp
            src/platform/macOS/MacWindow.h
            src/platform/macOS/MacPlatformUtils.cpp
            src/platform/macOS/FileDialog.mm
            src/platform/macOS/FileDialog.h
    )
elseif (WIN32)
    list(APPEND SOURCES
            src/platform/Windows/WindowsPlatformUtils.cpp
            src/platform/Windows/WindowsWindow.cpp
            src/platform/Windows/WindowsWindow.h
            src/platform/Windows/WindowsInput.cpp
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