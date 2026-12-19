#include "pch.h"

#include "Renderer.h"

#include "RenderCommand.h"
#include "Renderer2D.h"
#include "Shader.h"
#include "UniformBuffer.h"
#include "Bottleneck/Debug/Instrumentor.h"

namespace Bottleneck {
    struct RendererData {
        Renderer::Statistics Stats;

        struct CameraData {
            glm::mat4 ViewProjection;
        };

        CameraData CameraBuffer;
        Ref<UniformBuffer> CameraUniformBuffer;
    };

    static RendererData s_Data;

    void Renderer::Init() {
        BN_PROFILE_FUNCTION();

        RenderCommand::Init();
        //Renderer2D::Init();
        s_Data.CameraUniformBuffer = UniformBuffer::Create(sizeof(RendererData::CameraData), 0);
    }

    void Renderer::Shutdown() {
        BN_PROFILE_FUNCTION();

        //Renderer2D::Shutdown();
        s_Data = RendererData();
    }

    void Renderer::OnWindowResize(const uint32_t width, const uint32_t height) {
        RenderCommand::SetViewport(0, 0, width, height);
    }

    void Renderer::BeginScene(const EditorCamera& camera) {
        BN_PROFILE_FUNCTION();

        s_Data.CameraBuffer.ViewProjection = camera.getViewProjection();
        s_Data.CameraUniformBuffer->setData(&s_Data.CameraBuffer, sizeof(RendererData::CameraData), 0);
    }

    void Renderer::EndScene() {
        BN_PROFILE_FUNCTION();
    }

    void Renderer::Submit(const MeshRendererComponent& meshRenderer, const glm::mat4& transform, int entityID) {
        auto& vertexArrays = meshRenderer.Mesh->getVertexArrays();
        auto& materialIndices = meshRenderer.Mesh->getMaterialIndices();

        for (int i = 0; i < vertexArrays.size(); i += 1) {
            meshRenderer.Material->bind();

            auto& shader = meshRenderer.Material->getShader();
            shader->setMat4("u_Model", transform);
            shader->setInt("u_EntityID", entityID);

            vertexArrays[i]->bind();

            RenderCommand::DrawIndexed(vertexArrays[i]);

            s_Data.Stats.DrawCalls += 1;
            s_Data.Stats.IndexCount += vertexArrays[i]->getIndexBuffer()->getCount();
        }
    }

    void Renderer::ResetStats() {
        memset(&s_Data.Stats, 0, sizeof(Renderer2D::Statistics));
    }

    Renderer::Statistics Renderer::GetStats() {
        return s_Data.Stats;
    }
}
