#include "Shader.hpp"

#include <array>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace {

std::string readFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Nao foi possivel abrir shader: " + path);
    }

    std::ostringstream contents;
    contents << file.rdbuf();
    return contents.str();
}

std::string shaderLog(GLuint shader) {
    GLint length = 0;
    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
    if (length <= 1) {
        return {};
    }

    std::vector<char> log(static_cast<std::size_t>(length));
    glGetShaderInfoLog(shader, length, nullptr, log.data());
    return std::string(log.data());
}

std::string programLog(GLuint program) {
    GLint length = 0;
    glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
    if (length <= 1) {
        return {};
    }

    std::vector<char> log(static_cast<std::size_t>(length));
    glGetProgramInfoLog(program, length, nullptr, log.data());
    return std::string(log.data());
}

GLuint compile(GLenum type, const std::string& source, const std::string& path) {
    const GLuint shader = glCreateShader(type);
    if (shader == 0) {
        throw std::runtime_error("Nao foi possivel criar shader: " + path);
    }

    const char* sourceText = source.c_str();
    glShaderSource(shader, 1, &sourceText, nullptr);
    glCompileShader(shader);

    GLint compiled = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
    if (compiled != GL_TRUE) {
        const std::string log = shaderLog(shader);
        glDeleteShader(shader);
        throw std::runtime_error(
            "Falha ao compilar shader " + path + ":\n" + log);
    }

    return shader;
}

} // namespace

Shader::Shader(const std::string& vertexPath,
               const std::string& fragmentPath)
    : program_(0) {
    const std::string vertexSource = readFile(vertexPath);
    const std::string fragmentSource = readFile(fragmentPath);

    GLuint vertexShader = 0;
    GLuint fragmentShader = 0;

    try {
        vertexShader = compile(GL_VERTEX_SHADER, vertexSource, vertexPath);
        fragmentShader = compile(
            GL_FRAGMENT_SHADER, fragmentSource, fragmentPath);

        program_ = glCreateProgram();
        if (program_ == 0) {
            throw std::runtime_error("Nao foi possivel criar programa GLSL");
        }

        glAttachShader(program_, vertexShader);
        glAttachShader(program_, fragmentShader);
        glLinkProgram(program_);

        GLint linked = GL_FALSE;
        glGetProgramiv(program_, GL_LINK_STATUS, &linked);
        if (linked != GL_TRUE) {
            throw std::runtime_error(
                "Falha ao vincular shaders:\n" + programLog(program_));
        }
    } catch (...) {
        if (program_ != 0) {
            glDeleteProgram(program_);
            program_ = 0;
        }
        if (vertexShader != 0) {
            glDeleteShader(vertexShader);
        }
        if (fragmentShader != 0) {
            glDeleteShader(fragmentShader);
        }
        throw;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

Shader::~Shader() {
    if (program_ != 0) {
        glDeleteProgram(program_);
    }
}

void Shader::use() const {
    glUseProgram(program_);
}

void Shader::setMatrix4(const char* name, const Matrix4& matrix) const {
    const GLint location = glGetUniformLocation(program_, name);
    if (location < 0) {
        throw std::runtime_error(std::string("Uniform GLSL nao encontrado: ") +
                                 name);
    }

    std::array<GLfloat, 16> columnMajor{};
    for (int row = 0; row < 4; ++row) {
        for (int column = 0; column < 4; ++column) {
            columnMajor[static_cast<std::size_t>(column * 4 + row)] =
                static_cast<GLfloat>(matrix.at(row, column));
        }
    }

    glUniformMatrix4fv(location, 1, GL_FALSE, columnMajor.data());
}

void Shader::setVector3(const char* name, const Vector3& vector) const {
    const GLint location = glGetUniformLocation(program_, name);
    if (location < 0) {
        throw std::runtime_error(std::string("Uniform GLSL nao encontrado: ") +
                                 name);
    }
    glUniform3f(location,
                static_cast<GLfloat>(vector.x),
                static_cast<GLfloat>(vector.y),
                static_cast<GLfloat>(vector.z));
}

void Shader::setFloat(const char* name, float value) const {
    const GLint location = glGetUniformLocation(program_, name);
    if (location < 0) {
        throw std::runtime_error(std::string("Uniform GLSL nao encontrado: ") +
                                 name);
    }
    glUniform1f(location, value);
}

void Shader::setInt(const char* name, int value) const {
    const GLint location = glGetUniformLocation(program_, name);
    if (location < 0) {
        throw std::runtime_error(std::string("Uniform GLSL nao encontrado: ") +
                                 name);
    }
    glUniform1i(location, value);
}
