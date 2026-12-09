#pragma once

#include "Geometry.hpp"

#include <glad/gl.h>

#include <cstdint>
#include <vector>

class Mesh {
private:
    GLuint vertexArray_;
    GLuint vertexBuffer_;
    GLuint indexBuffer_;
    GLsizei indexCount_;
    GLenum primitive_;

public:
    explicit Mesh(GLenum primitive);
    Mesh(const std::vector<MeshVertex>& vertices,
         const std::vector<std::uint32_t>& indices,
         GLenum primitive);
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;

    void update(const std::vector<MeshVertex>& vertices,
                const std::vector<std::uint32_t>& indices);
    void draw() const;
};
