#include "pch.h"

#include "OpenGLVertexArray.h"

namespace Bottleneck {
    static GLenum shaderDataTypeToOpenGLBaseType(const ShaderDataType type) {
        switch (type) {
            case ShaderDataType::Float:
            case ShaderDataType::Float2:
            case ShaderDataType::Float3:
            case ShaderDataType::Float4:
            case ShaderDataType::Mat3:
            case ShaderDataType::Mat4:
                return GL_FLOAT;
            case ShaderDataType::Int:
            case ShaderDataType::Int2:
            case ShaderDataType::Int3:
            case ShaderDataType::Int4:
                return GL_INT;
            case ShaderDataType::Bool:
                return GL_BOOL;
            default:
                assert(false);
                return 0;
        }
    }

    OpenGLVertexArray::OpenGLVertexArray() {
        BN_PROFILE_FUNCTION();

        glGenVertexArrays(1, &m_rendererID);
        glBindVertexArray(m_rendererID);

        checkOpenGLError();
    }

    OpenGLVertexArray::~OpenGLVertexArray() {
        BN_PROFILE_FUNCTION();

        glDeleteVertexArrays(1, &m_rendererID);

        checkOpenGLError();
    }

    void OpenGLVertexArray::bind() const {
        BN_PROFILE_FUNCTION();

        glBindVertexArray(m_rendererID);

        checkOpenGLError();
    }

    void OpenGLVertexArray::unbind() const {
        BN_PROFILE_FUNCTION();

        glBindVertexArray(0);

        checkOpenGLError();
    }

    void OpenGLVertexArray::addVertexBuffer(const Ref<VertexBuffer>& vertexBuffer) {
        BN_PROFILE_FUNCTION();

        assert(!vertexBuffer->getLayout().getElements().empty());

        glBindVertexArray(m_rendererID);
        vertexBuffer->bind();

        const auto& layout = vertexBuffer->getLayout();
        for (const auto& element: layout) {
            switch (element.type) {
                case ShaderDataType::Float:
                case ShaderDataType::Float2:
                case ShaderDataType::Float3:
                case ShaderDataType::Float4: {
                    glEnableVertexAttribArray(m_vertexBufferIndex);
                    glVertexAttribPointer(m_vertexBufferIndex,
                                          element.getComponentCount(),
                                          shaderDataTypeToOpenGLBaseType(element.type),
                                          element.normalized ? GL_TRUE : GL_FALSE,
                                          layout.getStride(),
                                          (const void*) element.offset);
                    m_vertexBufferIndex += 1;
                    break;
                }
                case ShaderDataType::Int:
                case ShaderDataType::Int2:
                case ShaderDataType::Int3:
                case ShaderDataType::Int4:
                case ShaderDataType::Bool: {
                    glEnableVertexAttribArray(m_vertexBufferIndex);
                    glVertexAttribIPointer(m_vertexBufferIndex,
                                           element.getComponentCount(),
                                           shaderDataTypeToOpenGLBaseType(element.type),
                                           layout.getStride(),
                                           (const void*) element.offset);
                    m_vertexBufferIndex += 1;
                    break;
                }
                case ShaderDataType::Mat3:
                case ShaderDataType::Mat4: {
                    const uint8_t count = element.getComponentCount();
                    for (uint8_t i = 0; i < count; i += 1) {
                        glEnableVertexAttribArray(m_vertexBufferIndex);
                        glVertexAttribPointer(m_vertexBufferIndex,
                                              count,
                                              shaderDataTypeToOpenGLBaseType(element.type),
                                              element.normalized ? GL_TRUE : GL_FALSE,
                                              layout.getStride(),
                                              (const void*) (element.offset + sizeof(float) * count * i));
                        glVertexAttribDivisor(m_vertexBufferIndex, 1);
                        m_vertexBufferIndex += 1;
                    }
                    break;
                }
                default:
                    BN_CORE_ERROR("Shader data typ does not exist");
                    assert(false);
            }
        }

        m_vertexBuffers.push_back(vertexBuffer);

        checkOpenGLError();
    }

    void OpenGLVertexArray::setIndexBuffer(const Ref<IndexBuffer>& indexBuffer) {
        BN_PROFILE_FUNCTION();

        glBindVertexArray(m_rendererID);
        indexBuffer->bind();
        m_indexBuffer = indexBuffer;

        checkOpenGLError();
    }
}
