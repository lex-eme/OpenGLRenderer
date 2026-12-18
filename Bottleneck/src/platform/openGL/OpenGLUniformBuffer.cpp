#include "pch.h"

#include "OpenGLUtils.h"
#include "OpenGLUniformBuffer.h"

namespace Bottleneck {
    OpenGLUniformBuffer::OpenGLUniformBuffer(const uint32_t size, const uint32_t binding)
        : m_bindingPoint(binding) {
        BN_PROFILE_FUNCTION();

        glCall(glGenBuffers(1, &m_rendererID));
        glCall(glBindBuffer(GL_UNIFORM_BUFFER, m_rendererID));
        glCall(glBufferData(GL_UNIFORM_BUFFER, size, nullptr, GL_DYNAMIC_DRAW));
        glCall(glBindBuffer(GL_UNIFORM_BUFFER, 0));

        //glBindBufferRange(GL_UNIFORM_BUFFER, bindingPoint, ubo, 0, 2 * sizeof(glm::mat4));
        glCall(glBindBufferBase(GL_UNIFORM_BUFFER, binding, m_rendererID));

        checkOpenGLError();
    }

    OpenGLUniformBuffer::~OpenGLUniformBuffer() {
        BN_PROFILE_FUNCTION();

        glCall(glDeleteBuffers(1, &m_rendererID));

        checkOpenGLError();
    }

    void OpenGLUniformBuffer::setData(const void *data, const uint32_t size, const uint32_t offset) {
        BN_PROFILE_FUNCTION();

        glBindBuffer(GL_UNIFORM_BUFFER, m_rendererID);
        glBufferSubData(GL_UNIFORM_BUFFER, offset, size, data);
        glBindBuffer(GL_UNIFORM_BUFFER, 0);

        checkOpenGLError();
    }
}
