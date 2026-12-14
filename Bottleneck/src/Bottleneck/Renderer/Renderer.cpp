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

        Ref<Texture> DefaultTexture;
    };

    static RendererData s_Data;

    void Renderer::Init() {
        BN_PROFILE_FUNCTION();

        RenderCommand::Init();
        //Renderer2D::Init();
        s_Data.CameraUniformBuffer = UniformBuffer::Create(sizeof(RendererData::CameraData), 0);

        s_Data.DefaultTexture = Texture2D::Create(1, 1);
        uint32_t whiteTextureData = 0xffff00ff;
        s_Data.DefaultTexture->setData(&whiteTextureData, sizeof(uint32_t));
    }

    void Renderer::Shutdown() {
        BN_PROFILE_FUNCTION();

        Renderer2D::Shutdown();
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

    void Renderer::Submit(const Ref<Mesh>& mesh, const Ref<Material>& material, const glm::mat4& transform,
                          const int entityID) {
        auto& shader = material->getShader();

        shader->bind();
        shader->setMat4("u_Model", transform);
        shader->setInt("u_EntityID", entityID);

        if (material->getAlbedo()) {
            material->getAlbedo()->bind(0);
        } else {
            s_Data.DefaultTexture->bind(0);
        }
        auto& vertexArray = mesh->getVertexArray();
        vertexArray->bind();
        RenderCommand::DrawIndexed(vertexArray);

        s_Data.Stats.DrawCalls += 1;
        s_Data.Stats.IndexCount += mesh->getVertexArray()->getIndexBuffer()->getCount();
    }

    void Renderer::ResetStats() {
        memset(&s_Data.Stats, 0, sizeof(Renderer2D::Statistics));
    }

    Renderer::Statistics Renderer::GetStats() {
        return s_Data.Stats;
    }
}
