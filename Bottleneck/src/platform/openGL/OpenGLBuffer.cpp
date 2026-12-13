#include "pch.h"

#include "OpenGLBuffer.h"

namespace Bottleneck {
    ////////////////////////////////////////////////////////////
    // VertexBuffer ////////////////////////////////////////////
    ////////////////////////////////////////////////////////////

    OpenGLVertexBuffer::OpenGLVertexBuffer(const uint32_t size) {
        BN_PROFILE_FUNCTION();

        glGenBuffers(1, &m_rendererID);
        glBindBuffer(GL_ARRAY_BUFFER, m_rendererID);
        glBufferData(GL_ARRAY_BUFFER, size, nullptr, GL_DYNAMIC_DRAW);

        checkOpenGLError();
    }

    OpenGLVertexBuffer::OpenGLVertexBuffer(const float* vertices, const uint32_t size) {
        BN_PROFILE_FUNCTION();

        glGenBuffers(1, &m_rendererID);
        glBindBuffer(GL_ARRAY_BUFFER, m_rendererID);
        glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);
        //glBindBuffer(GL_ARRAY_BUFFER, 0);

        checkOpenGLError();
    }

    OpenGLVertexBuffer::~OpenGLVertexBuffer() {
        BN_PROFILE_FUNCTION();

        glDeleteBuffers(1, &m_rendererID);

        checkOpenGLError();
    }

    void OpenGLVertexBuffer::bind() const {
        BN_PROFILE_FUNCTION();

        glBindBuffer(GL_ARRAY_BUFFER, m_rendererID);

        checkOpenGLError();
    }

    void OpenGLVertexBuffer::unbind() const {
        BN_PROFILE_FUNCTION();

        glBindBuffer(GL_ARRAY_BUFFER, 0);

        checkOpenGLError();
    }

    void OpenGLVertexBuffer::setLayout(const BufferLayout& layout) {
        m_layout = layout;
    }

    void OpenGLVertexBuffer::setData(const void* data, const uint32_t size) {
        glBindBuffer(GL_ARRAY_BUFFER, m_rendererID);
        glBufferSubData(GL_ARRAY_BUFFER, 0, size, data);

        checkOpenGLError();
    }

    ////////////////////////////////////////////////////////////
    // IndexBuffer /////////////////////////////////////////////
    ////////////////////////////////////////////////////////////

    OpenGLIndexBuffer::OpenGLIndexBuffer(const uint32_t* indices, const uint32_t count)
        : m_count(count) {
        BN_PROFILE_FUNCTION();

        glGenBuffers(1, &m_rendererID);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_rendererID);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, count * sizeof(uint32_t), indices, GL_STATIC_DRAW);
        //glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

        checkOpenGLError();
    }

    OpenGLIndexBuffer::~OpenGLIndexBuffer() {
        BN_PROFILE_FUNCTION();

        glDeleteBuffers(1, &m_rendererID);

        checkOpenGLError();
    }

    void OpenGLIndexBuffer::bind() const {
        BN_PROFILE_FUNCTION();

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_rendererID);

        checkOpenGLError();
    }

    void OpenGLIndexBuffer::unbind() const {
        BN_PROFILE_FUNCTION();

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

        checkOpenGLError();
    }
}
