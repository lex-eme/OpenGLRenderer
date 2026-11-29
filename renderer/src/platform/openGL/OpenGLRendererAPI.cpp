#include "pch.h"

#include "OpenGLRendererAPI.h"

namespace Bottleneck {
    void OpenGLRendererAPI::init() {
        BN_PROFILE_FUNCTION();

        BN_CORE_INFO("Initialization of OpenGL Render API");
        // can enable blend if needed
        // glEnable(GL_BLEND);
        // can set blending function
        // glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_DEPTH_TEST);
        //glDepthFunc(GL_LEQUAL);
    }

    void OpenGLRendererAPI::setViewport(const uint32_t x, const uint32_t y, const uint32_t width,
                                        const uint32_t height) {
        glViewport(x, y, width, height);
    }

    void OpenGLRendererAPI::setClearColor(const glm::vec4& color) {
        glClearColor(color.r, color.g, color.b, color.a);
    }

    void OpenGLRendererAPI::clear() {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void OpenGLRendererAPI::drawIndexed(const Ref<VertexArray>& vertexArray, const uint32_t indexCount) {
        const uint32_t count = indexCount ? vertexArray->getIndexBuffer()->getCount() : indexCount;
        glDrawElements(GL_TRIANGLES, count, GL_UNSIGNED_INT, nullptr);
        glBindTexture(GL_TEXTURE_2D, 0);
    }
}
