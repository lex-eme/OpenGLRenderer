#include "pch.h"

#include "OpenGLShader.h"

namespace Bottleneck {
    static GLenum shaderTypeFromString(const std::string& type) {
        if (type == "vertex") {
            return GL_VERTEX_SHADER;
        }
        if (type == "fragment" || type == "pixel") {
            return GL_FRAGMENT_SHADER;
        }

        BN_CORE_ERROR("Unknown shader type '{0}'", type);
        assert(false);
        return 0;
    }

    OpenGLShader::OpenGLShader(const std::string& filepath) {
        BN_PROFILE_FUNCTION();

        const std::string source = readFile(filepath);
        const auto shaderSources = preProcess(source);
        compile(shaderSources);

        auto lastSlash = filepath.find_last_of("/\\");
        lastSlash = lastSlash == std::string::npos ? 0 : lastSlash + 1;
        const auto lastDot = filepath.rfind('.');

        const auto count = lastDot == std::string::npos ? filepath.size() - lastSlash : lastDot - lastSlash;
        m_name = filepath.substr(lastSlash, count);

        checkOpenGLError();
    }

    OpenGLShader::OpenGLShader(const std::string& name, const std::string& vertexSrc, const std::string& fragmentSrc) {
        BN_PROFILE_FUNCTION();

        std::unordered_map<GLenum, std::string> shaderSources;
        shaderSources[GL_VERTEX_SHADER] = vertexSrc;
        shaderSources[GL_FRAGMENT_SHADER] = fragmentSrc;
        compile(shaderSources);

        checkOpenGLError();
    }

    OpenGLShader::~OpenGLShader() {
        BN_PROFILE_FUNCTION();

        glDeleteProgram(m_rendererID);

        checkOpenGLError();
    }

    void OpenGLShader::bind() const {
        BN_PROFILE_FUNCTION();

        glUseProgram(m_rendererID);

        checkOpenGLError();
    }

    void OpenGLShader::unbind() const {
        BN_PROFILE_FUNCTION();

        glUseProgram(0);

        checkOpenGLError();
    }

    void OpenGLShader::setUniformBufferBinding(const std::string& name, const uint32_t bindingPoint) {
        BN_PROFILE_FUNCTION();

        const unsigned int index = glGetUniformBlockIndex(m_rendererID, name.c_str());
        glUniformBlockBinding(m_rendererID, index, bindingPoint);

        checkOpenGLError();
    }

    void OpenGLShader::uploadUniformInt(const std::string& name, const int value) {
        BN_PROFILE_FUNCTION();

        const GLint location = glGetUniformLocation(m_rendererID, name.c_str());
        glProgramUniform1i(m_rendererID, location, value);

        checkOpenGLError();
    }

    void OpenGLShader::uploadUniformIntArray(const std::string& name, int* values, uint32_t count) {
        BN_PROFILE_FUNCTION();

        const GLint location = glGetUniformLocation(m_rendererID, name.c_str());
        glProgramUniform1iv(m_rendererID, location, count, values);

        checkOpenGLError();
    }

    void OpenGLShader::uploadUniformFloat(const std::string& name, const float value) {
        BN_PROFILE_FUNCTION();

        const GLint location = glGetUniformLocation(m_rendererID, name.c_str());
        glProgramUniform1f(m_rendererID, location, value);

        checkOpenGLError();
    }

    void OpenGLShader::uploadUniformFloat2(const std::string& name, const glm::vec2& value) {
        BN_PROFILE_FUNCTION();

        const GLint location = glGetUniformLocation(m_rendererID, name.c_str());
        glProgramUniform2fv(m_rendererID, location, 1, glm::value_ptr(value));

        checkOpenGLError();
    }

    void OpenGLShader::uploadUniformFloat3(const std::string& name, const glm::vec3& value) {
        BN_PROFILE_FUNCTION();

        const GLint location = glGetUniformLocation(m_rendererID, name.c_str());
        glProgramUniform3fv(m_rendererID, location, 1, glm::value_ptr(value));

        checkOpenGLError();
    }

    void OpenGLShader::uploadUniformFloat4(const std::string& name, const glm::vec4& value) {
        BN_PROFILE_FUNCTION();

        const GLint location = glGetUniformLocation(m_rendererID, name.c_str());
        glProgramUniform4fv(m_rendererID, location, 1, glm::value_ptr(value));

        checkOpenGLError();
    }

    void OpenGLShader::uploadUniformMat3(const std::string& name, const glm::mat3& matrix) {
        BN_PROFILE_FUNCTION();

        const GLint location = glGetUniformLocation(m_rendererID, name.c_str());
        glProgramUniformMatrix3fv(m_rendererID, location, 1, GL_FALSE, glm::value_ptr(matrix));

        checkOpenGLError();
    }

    void OpenGLShader::uploadUniformMat4(const std::string& name, const glm::mat4& matrix) {
        BN_PROFILE_FUNCTION();

        const GLint location = glGetUniformLocation(m_rendererID, name.c_str());
        glProgramUniformMatrix4fv(m_rendererID, location, 1, GL_FALSE, glm::value_ptr(matrix));

        checkOpenGLError();
    }

    std::string OpenGLShader::readFile(const std::string& filepath) {
        BN_PROFILE_FUNCTION();

        std::ifstream in(filepath, std::ios::in | std::ios::binary);

        std::string result;
        if (in) {
            in.seekg(0, std::ios::end);
            result.resize(in.tellg());
            in.seekg(0, std::ios::beg);
            in.read(&result[0], result.size());
        } else {
            BN_CORE_ERROR("Could not open file '{0}'", filepath);
        }

        return result;
    }

    std::unordered_map<unsigned int, std::string> OpenGLShader::preProcess(const std::string& source) {
        BN_PROFILE_FUNCTION();

        std::unordered_map<unsigned int, std::string> shaderSources;

        const char* typeToken = "#type";
        const size_t typeTokenLength = strlen(typeToken);
        std::string::size_type pos = source.find(typeToken, 0);
        while (pos != std::string::npos) {
            const size_t eol = source.find_first_of("\r\n", pos);
            if (eol == std::string::npos) {
                BN_CORE_ERROR("Syntax error");
                assert(false);
            }
            const size_t begin = pos + typeTokenLength + 1;
            std::string type = source.substr(begin, eol - begin);
            GLenum shaderType = shaderTypeFromString(type);

            const size_t nextLinePos = source.find_first_not_of("\r\n", eol);
            pos = source.find(typeToken, nextLinePos);
            shaderSources[shaderType] = (pos == std::string::npos)
                                            ? source.substr(nextLinePos)
                                            : source.substr(nextLinePos, pos - nextLinePos);
        }

        return shaderSources;
    }

    void OpenGLShader::compile(const std::unordered_map<GLenum, std::string>& shaderSources) {
        BN_PROFILE_FUNCTION();

        assert(shaderSources.size() <= 2);
        const GLuint program = glCreateProgram();
        std::array<GLenum, 2> glShaderIDs;
        int glShaderIDIndex = 0;

        for (const auto& [type, source]: shaderSources) {
            const GLuint shader = glCreateShader(type);

            const GLchar* sourceCStr = source.c_str();
            glShaderSource(shader, 1, &sourceCStr, 0);
            glCompileShader(shader);

            GLint isCompiled = 0;
            glGetShaderiv(shader, GL_COMPILE_STATUS, &isCompiled);
            if (isCompiled == GL_FALSE) {
                GLint maxLength = 0;
                glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &maxLength);

                // The maxLength includes the NULL character
                std::vector<GLchar> infoLog(maxLength);
                glGetShaderInfoLog(shader, maxLength, &maxLength, &infoLog[0]);

                // We don't need the shader anymore.
                glDeleteShader(shader);
                glDeleteProgram(program);

                BN_CORE_ERROR("{0}", infoLog.data());
                assert(false);
            }

            glAttachShader(program, shader);
            glShaderIDs[glShaderIDIndex] = shader;
            glShaderIDIndex += 1;
        }

        m_rendererID = program;

        // Link our program
        glLinkProgram(program);

        // Note the different functions here: glGetProgram* instead of glGetShader*.
        GLint isLinked = 0;
        glGetProgramiv(program, GL_LINK_STATUS, (int*) &isLinked);
        if (isLinked == GL_FALSE) {
            GLint maxLength = 0;
            glGetProgramiv(program, GL_INFO_LOG_LENGTH, &maxLength);

            // The maxLength includes the NULL character
            std::vector<GLchar> infoLog(maxLength);
            glGetProgramInfoLog(program, maxLength, &maxLength, &infoLog[0]);

            // We don't need the program anymore.
            glDeleteProgram(program);
            // Don't leak shaders either.
            for (int i = 0; i < glShaderIDIndex; i += 1) {
                glDeleteShader(glShaderIDs[i]);
            }

            BN_CORE_ERROR("{0}", infoLog.data());
            assert(false);
        }

        for (int i = 0; i < glShaderIDIndex; i += 1) {
            glDetachShader(program, glShaderIDs[i]);
        }
    }
}
