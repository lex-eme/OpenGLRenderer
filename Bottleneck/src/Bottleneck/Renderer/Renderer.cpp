#include "pch.h"

#include "Renderer.h"

#include "Framebuffer.h"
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
            glm::vec4 Position; // vec4 for the alignment
        };

        struct DirectionalLightData {
            glm::vec4 Direction; // vec4 for the alignment
            glm::vec4 Color; // vec4 for the alignment
            glm::vec4 Intensity; // vec4 for the alignment
        };

        CameraData CameraBuffer;
        Ref<UniformBuffer> CameraUniformBuffer;

        DirectionalLightData DirectionalLightBuffer;
        Ref<UniformBuffer> DirectionalLightUniformBuffer;

        Ref<Shader> ShadowMapShader;
        glm::mat4 LightSpaceMatrix;

        Ref<Framebuffer> FinalFramebuffer;
        Ref<Framebuffer> ShadowMapFramebuffer;

        struct Renderable {
            glm::mat4 Transform;
            Ref<VertexArray> VertexArray;
            Ref<Material> Material;
            uint32_t EntityID;
        };

        std::vector<Renderable> Renderables;
    };

    static RendererData s_Data;

    void Renderer::Init() {
        BN_PROFILE_FUNCTION();

        const Ref<Texture2D> whiteTexture = Texture2D::Create("White", 1, 1);
        uint32_t whiteTextureData = 0xffffffff;
        whiteTexture->setData(&whiteTextureData, sizeof(uint32_t));
        TextureLibrary::Add(whiteTexture);

        const Ref<Texture2D> blackTexture = Texture2D::Create("Black", 1, 1);
        uint32_t blackTextureData = 0xff000000;
        blackTexture->setData(&blackTextureData, sizeof(uint32_t));
        TextureLibrary::Add(blackTexture);

        RenderCommand::Init();
        s_Data.CameraUniformBuffer = UniformBuffer::Create(sizeof(RendererData::CameraData), 0);
        s_Data.DirectionalLightUniformBuffer = UniformBuffer::Create(sizeof(RendererData::DirectionalLightData), 1);

        s_Data.ShadowMapShader = ShaderLibrary::Load("assets/shaders/ShadowMap.glsl");
        s_Data.LightSpaceMatrix = glm::mat4(1.0f);
    }

    void Renderer::Shutdown() {
        BN_PROFILE_FUNCTION();

        s_Data = RendererData();
    }

    void Renderer::BeginScene(const EditorCamera& camera, const Ref<Framebuffer>& finalFramebuffer,
                              const Ref<Framebuffer>& shadowMapFramebuffer) {
        BN_PROFILE_FUNCTION();

        s_Data.CameraBuffer.ViewProjection = camera.getViewProjection();
        s_Data.CameraBuffer.Position = glm::vec4(camera.getPosition(), 1.0f);
        s_Data.CameraUniformBuffer->setData(&s_Data.CameraBuffer, sizeof(RendererData::CameraData), 0);

        s_Data.DirectionalLightBuffer.Color = glm::vec4(1.0f);
        s_Data.DirectionalLightBuffer.Intensity = glm::vec4(0.1f, 0.4, 0.5f, 1.0f);
        s_Data.DirectionalLightBuffer.Direction = glm::vec4(0.0f, -1.0f, 0.0f, 1.0f);
        s_Data.DirectionalLightUniformBuffer->setData(&s_Data.DirectionalLightBuffer,
                                                      sizeof(RendererData::DirectionalLightBuffer), 0);

        s_Data.FinalFramebuffer = finalFramebuffer;
        s_Data.ShadowMapFramebuffer = shadowMapFramebuffer;
    }

    void Renderer::BeginScene(const EditorCamera& camera, const DirectionalLightComponent& light,
                              const glm::vec3& direction, TransformComponent& transform,
                              const Ref<Framebuffer>& finalFramebuffer, const Ref<Framebuffer>& shadowMapFramebuffer) {
        BN_PROFILE_FUNCTION();

        s_Data.CameraBuffer.ViewProjection = camera.getViewProjection();
        s_Data.CameraBuffer.Position = glm::vec4(camera.getPosition(), 1.0f);
        s_Data.CameraUniformBuffer->setData(&s_Data.CameraBuffer, sizeof(RendererData::CameraData), 0);

        s_Data.DirectionalLightBuffer.Color = glm::vec4(light.Color, 1.0f);
        s_Data.DirectionalLightBuffer.Intensity = glm::vec4(light.Intensity, 1.0f);
        s_Data.DirectionalLightBuffer.Direction = glm::vec4(direction, 1.0f);
        s_Data.DirectionalLightUniformBuffer->setData(&s_Data.DirectionalLightBuffer,
                                                      sizeof(RendererData::DirectionalLightBuffer), 0);

        const glm::mat4 lightProjection = glm::ortho(-light.Right, light.Right, -light.Right, light.Right, light.Near,
                                                     light.Far);
        transform.Translation = -direction * light.Distance;
        const glm::mat4 lightView = glm::lookAt(transform.Translation,
                                                glm::vec3(0.0f, 0.0f, 0.0f),
                                                glm::vec3(0.0f, 1.0f, 0.0f));
        s_Data.LightSpaceMatrix = lightProjection * lightView;
        s_Data.FinalFramebuffer = finalFramebuffer;
        s_Data.ShadowMapFramebuffer = shadowMapFramebuffer;
    }

    void Renderer::EndScene() {
        BN_PROFILE_FUNCTION();

        s_Data.ShadowMapFramebuffer->bind();
        RenderCommand::Clear();
        RenderCommand::SetFaceCulling(true, false);

        // Render shadow map
        s_Data.ShadowMapShader->bind();
        for (auto& renderable: s_Data.Renderables) {
            s_Data.ShadowMapShader->setMat4("u_Model", renderable.Transform);
            s_Data.ShadowMapShader->setMat4("u_LightSpaceMatrix", s_Data.LightSpaceMatrix);
            renderable.VertexArray->bind();
            RenderCommand::DrawIndexed(renderable.VertexArray);
        }

        // Bind base framebuffer
        s_Data.FinalFramebuffer->bind();
        RenderCommand::SetClearColor({0.1f, 0.2f, 0.5f, 1});
        RenderCommand::Clear();
        RenderCommand::SetFaceCulling(true, true);
        s_Data.FinalFramebuffer->clearAttachment(1, -1);

        // Render objects
        for (auto& [Transform, VertexArray, Material, EntityID]: s_Data.Renderables) {
            Material->bind();

            auto& shader = Material->getShader();
            shader->setMat4("u_Model", Transform);
            shader->setInt("u_EntityID", EntityID);
            shader->setMat4("u_LightSpaceMatrix", s_Data.LightSpaceMatrix);

            shader->setInt("u_ShadowMap", 16);
            s_Data.ShadowMapFramebuffer->bindDepthAttachment(16);

            VertexArray->bind();

            RenderCommand::DrawIndexed(VertexArray);

            s_Data.Stats.DrawCalls += 1;
            s_Data.Stats.IndexCount += VertexArray->getIndexBuffer()->getCount();
        }

        s_Data.Renderables.clear();
    }

    void Renderer::EndRuntimeScene() {
        BN_PROFILE_FUNCTION();

        s_Data.ShadowMapFramebuffer->bind();
        RenderCommand::Clear();
        RenderCommand::SetFaceCulling(true, false);

        // Render shadow map
        s_Data.ShadowMapShader->bind();
        for (auto& renderable: s_Data.Renderables) {
            s_Data.ShadowMapShader->setMat4("u_Model", renderable.Transform);
            s_Data.ShadowMapShader->setMat4("u_LightSpaceMatrix", s_Data.LightSpaceMatrix);
            renderable.VertexArray->bind();
            RenderCommand::DrawIndexed(renderable.VertexArray);
        }

        // Bind base framebuffer
        s_Data.FinalFramebuffer->bind();
        RenderCommand::SetClearColor({0.1f, 0.2f, 0.5f, 1});
        RenderCommand::Clear();
        RenderCommand::SetFaceCulling(true, true);

        // Render objects
        for (auto& [Transform, VertexArray, Material, EntityID]: s_Data.Renderables) {
            Material->bind();

            auto& shader = Material->getShader();
            shader->setMat4("u_Model", Transform);
            shader->setInt("u_EntityID", EntityID);
            shader->setMat4("u_LightSpaceMatrix", s_Data.LightSpaceMatrix);

            shader->setInt("u_ShadowMap", 16);
            s_Data.ShadowMapFramebuffer->bindDepthAttachment(16);

            VertexArray->bind();

            RenderCommand::DrawIndexed(VertexArray);

            s_Data.Stats.DrawCalls += 1;
            s_Data.Stats.IndexCount += VertexArray->getIndexBuffer()->getCount();
        }

        s_Data.Renderables.clear();
    }

    void Renderer::Submit(const MeshRendererComponent& meshRenderer, const glm::mat4& transform, const int entityID) {
        BN_PROFILE_FUNCTION();

        auto& vertexArrays = meshRenderer.Mesh->getVertexArrays();
        auto& materialIndices = meshRenderer.Mesh->getMaterialIndices();

        for (int i = 0; i < vertexArrays.size(); i += 1) {
            s_Data.Renderables.emplace_back(transform, vertexArrays[i], meshRenderer.Materials[materialIndices[i]],
                                            entityID);
        }
    }

    void Renderer::ResetStats() {
        BN_PROFILE_FUNCTION();

        memset(&s_Data.Stats, 0, sizeof(Renderer2D::Statistics));
    }

    Renderer::Statistics Renderer::GetStats() {
        return s_Data.Stats;
    }
}
