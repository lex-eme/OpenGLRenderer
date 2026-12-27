#include "pch.h"

#include "OpenGLUtils.h"
#include "OpenGLRendererAPI.h"

namespace Bottleneck {
    void OpenGLRendererAPI::init() {
        BN_PROFILE_FUNCTION();

        BN_CORE_INFO("Initialization of OpenGL Render API");
        glCall(glEnable(GL_BLEND));
        glCall(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));

        glCall(glEnable(GL_DEPTH_TEST));
        glCall(glEnable(GL_CULL_FACE));
        //glDepthFunc(GL_LEQUAL);
    }

    void OpenGLRendererAPI::setViewport(const uint32_t x, const uint32_t y, const uint32_t width,
                                        const uint32_t height) {
        glCall(glViewport(x, y, width, height));
    }

    void OpenGLRendererAPI::setClearColor(const glm::vec4& color) {
        glCall(glClearColor(color.r, color.g, color.b, color.a));
    }

    void OpenGLRendererAPI::setFaceCulling(const bool active, const bool backFace) {
        BN_PROFILE_FUNCTION();

        if (active) {
            glCall(glEnable(GL_CULL_FACE));
            glCall(glCullFace(backFace ? GL_BACK : GL_FRONT));
        } else {
            glCall(glDisable(GL_CULL_FACE));
        }
    }

    void OpenGLRendererAPI::setFramebufferSRGB(const bool active) {
        BN_PROFILE_FUNCTION();

        if (active) {
            glCall(glEnable(GL_FRAMEBUFFER_SRGB));
        } else {
            glCall(glDisable(GL_FRAMEBUFFER_SRGB));
        }
    }

    void OpenGLRendererAPI::clear() {
        BN_PROFILE_FUNCTION();

        glCall(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));
    }

    void OpenGLRendererAPI::drawIndexed(const Ref<VertexArray>& vertexArray, const uint32_t indexCount) {
        BN_PROFILE_FUNCTION();

        const uint32_t count = indexCount == 0 ? vertexArray->getIndexBuffer()->getCount() : indexCount;
        glCall(glDrawElements(GL_TRIANGLES, count, GL_UNSIGNED_INT, nullptr));
    }
}
