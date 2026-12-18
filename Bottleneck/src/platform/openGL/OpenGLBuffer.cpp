#include "pch.h"

#include "OpenGLUtils.h"
#include "OpenGLBuffer.h"

namespace Bottleneck {
    ////////////////////////////////////////////////////////////
    // VertexBuffer ////////////////////////////////////////////
    ////////////////////////////////////////////////////////////

    OpenGLVertexBuffer::OpenGLVertexBuffer(const uint32_t size) {
        BN_PROFILE_FUNCTION();

        glCall(glGenBuffers(1, &m_rendererID));
        glCall(glBindBuffer(GL_ARRAY_BUFFER, m_rendererID));
        glCall(glBufferData(GL_ARRAY_BUFFER, size, nullptr, GL_DYNAMIC_DRAW));
    }

    OpenGLVertexBuffer::OpenGLVertexBuffer(const float* vertices, const uint32_t size) {
        BN_PROFILE_FUNCTION();

        glCall(glGenBuffers(1, &m_rendererID));
        glCall(glBindBuffer(GL_ARRAY_BUFFER, m_rendererID));
        glCall(glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW));
        //glBindBuffer(GL_ARRAY_BUFFER, 0);
    }

    OpenGLVertexBuffer::~OpenGLVertexBuffer() {
        BN_PROFILE_FUNCTION();

        glCall(glDeleteBuffers(1, &m_rendererID));
    }

    void OpenGLVertexBuffer::bind() const {
        BN_PROFILE_FUNCTION();

        glCall(glBindBuffer(GL_ARRAY_BUFFER, m_rendererID));
    }

    void OpenGLVertexBuffer::unbind() const {
        BN_PROFILE_FUNCTION();

        glCall(glBindBuffer(GL_ARRAY_BUFFER, 0));
    }

    void OpenGLVertexBuffer::setLayout(const BufferLayout& layout) {
        m_layout = layout;
    }

    void OpenGLVertexBuffer::setData(const void* data, const uint32_t size) {
        glCall(glBindBuffer(GL_ARRAY_BUFFER, m_rendererID));
        glCall(glBufferSubData(GL_ARRAY_BUFFER, 0, size, data));
    }

    ////////////////////////////////////////////////////////////
    // IndexBuffer /////////////////////////////////////////////
    ////////////////////////////////////////////////////////////

    OpenGLIndexBuffer::OpenGLIndexBuffer(const uint32_t* indices, const uint32_t count)
        : m_count(count) {
        BN_PROFILE_FUNCTION();

        glCall(glGenBuffers(1, &m_rendererID));
        glCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_rendererID));
        glCall(glBufferData(GL_ELEMENT_ARRAY_BUFFER, count * sizeof(uint32_t), indices, GL_STATIC_DRAW));
        //glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    }

    OpenGLIndexBuffer::~OpenGLIndexBuffer() {
        BN_PROFILE_FUNCTION();

        glCall(glDeleteBuffers(1, &m_rendererID));
    }

    void OpenGLIndexBuffer::bind() const {
        BN_PROFILE_FUNCTION();

        glCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_rendererID));
    }

    void OpenGLIndexBuffer::unbind() const {
        BN_PROFILE_FUNCTION();

        glCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0));
    }
}
