#pragma once

#include "Matrix4.hpp"

#include <glad/gl.h>

#include <string>

class Shader {
private:
    GLuint program_;

public:
    Shader(const std::string& vertexPath, const std::string& fragmentPath);
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    void use() const;
    void setMatrix4(const char* name, const Matrix4& matrix) const;
    void setVector3(const char* name, const Vector3& vector) const;
    void setFloat(const char* name, float value) const;
    void setInt(const char* name, int value) const;
};
