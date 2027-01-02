#pragma once

#include "EditorCamera.h"
#include "Framebuffer.h"
#include "Mesh.h"
#include "Renderer2D.h"
#include "RendererAPI.h"

namespace Bottleneck {
    class Renderer {
    public:
        struct Statistics {
            uint32_t DrawCalls = 0;
            uint32_t IndexCount = 0;

            [[nodiscard]] uint32_t GetTotalIndexCount() const { return IndexCount; }
            [[nodiscard]] uint32_t GetTotalTriCount() const { return IndexCount / 3; }
        };

        static void Init();
        static void Shutdown();

        static void BeginScene(const EditorCamera& camera, const Ref<Framebuffer>& finalFramebuffer, const Ref<Framebuffer>& shadowMapFramebuffer); // set camera, lights, environments, etc
        static void BeginScene(const EditorCamera& camera, const DirectionalLightComponent& light, const glm::vec3& direction, TransformComponent& transform, const Ref<Framebuffer>& finalFramebuffer, const Ref<Framebuffer>& shadowMapFramebuffer); // set camera, lights, environments, etc
        static void EndScene();
        static void EndRuntimeScene();

        static void Submit(const MeshRendererComponent& meshRenderer, const glm::mat4& transform = glm::mat4(1.0f), int entityID = -1);

        static void ResetStats();
        static Statistics GetStats();

        static RendererAPI::API GetAPI() { return RendererAPI::GetAPI(); }
    };
}
