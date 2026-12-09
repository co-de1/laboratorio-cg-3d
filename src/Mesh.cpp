#include "Mesh.hpp"

#include <cstddef>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <utility>

static_assert(std::is_standard_layout<MeshVertex>::value,
              "MeshVertex precisa ter layout padrao");

Mesh::Mesh(GLenum primitive)
    : vertexArray_(0),
      vertexBuffer_(0),
      indexBuffer_(0),
      indexCount_(0),
      primitive_(primitive) {
    glGenVertexArrays(1, &vertexArray_);
    glGenBuffers(1, &vertexBuffer_);
    glGenBuffers(1, &indexBuffer_);
    if (vertexArray_ == 0 || vertexBuffer_ == 0 || indexBuffer_ == 0) {
        if (indexBuffer_ != 0) {
            glDeleteBuffers(1, &indexBuffer_);
            indexBuffer_ = 0;
        }
        if (vertexBuffer_ != 0) {
            glDeleteBuffers(1, &vertexBuffer_);
            vertexBuffer_ = 0;
        }
        if (vertexArray_ != 0) {
            glDeleteVertexArrays(1, &vertexArray_);
            vertexArray_ = 0;
        }
        throw std::runtime_error("Falha ao criar recursos OpenGL para Mesh");
    }

    glBindVertexArray(vertexArray_);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer_);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer_);
    glVertexAttribPointer(
        0, 3, GL_FLOAT, GL_FALSE, sizeof(MeshVertex),
        reinterpret_cast<void*>(offsetof(MeshVertex, x)));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        1, 3, GL_FLOAT, GL_FALSE, sizeof(MeshVertex),
        reinterpret_cast<void*>(offsetof(MeshVertex, r)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(
        2, 3, GL_FLOAT, GL_FALSE, sizeof(MeshVertex),
        reinterpret_cast<void*>(offsetof(MeshVertex, nx)));
    glEnableVertexAttribArray(2);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

Mesh::Mesh(const std::vector<MeshVertex>& vertices,
           const std::vector<std::uint32_t>& indices,
           GLenum primitive)
    : Mesh(primitive) {
    update(vertices, indices);
}

void Mesh::update(const std::vector<MeshVertex>& vertices,
                  const std::vector<std::uint32_t>& indices) {
    if (vertices.empty() || indices.empty()) {
        throw std::invalid_argument("Mesh requer vertices e indices");
    }
    if (indices.size() >
        static_cast<std::size_t>(std::numeric_limits<GLsizei>::max())) {
        throw std::length_error("Mesh possui indices demais");
    }
    for (const std::uint32_t index : indices) {
        if (index >= vertices.size()) {
            throw std::invalid_argument("Mesh possui indice fora dos vertices");
        }
    }

    indexCount_ = static_cast<GLsizei>(indices.size());
    glBindVertexArray(vertexArray_);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer_);
    glBufferData(GL_ARRAY_BUFFER,
                 static_cast<GLsizeiptr>(vertices.size() * sizeof(MeshVertex)),
                 vertices.data(),
                 GL_DYNAMIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer_);
    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(indices.size() * sizeof(std::uint32_t)),
        indices.data(),
        GL_DYNAMIC_DRAW);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

Mesh::~Mesh() {
    if (indexBuffer_ != 0) {
        glDeleteBuffers(1, &indexBuffer_);
    }
    if (vertexBuffer_ != 0) {
        glDeleteBuffers(1, &vertexBuffer_);
    }
    if (vertexArray_ != 0) {
        glDeleteVertexArrays(1, &vertexArray_);
    }
}

Mesh::Mesh(Mesh&& other) noexcept
    : vertexArray_(std::exchange(other.vertexArray_, 0)),
      vertexBuffer_(std::exchange(other.vertexBuffer_, 0)),
      indexBuffer_(std::exchange(other.indexBuffer_, 0)),
      indexCount_(std::exchange(other.indexCount_, 0)),
      primitive_(other.primitive_) {
}

Mesh& Mesh::operator=(Mesh&& other) noexcept {
    if (this != &other) {
        if (indexBuffer_ != 0) {
            glDeleteBuffers(1, &indexBuffer_);
        }
        if (vertexBuffer_ != 0) {
            glDeleteBuffers(1, &vertexBuffer_);
        }
        if (vertexArray_ != 0) {
            glDeleteVertexArrays(1, &vertexArray_);
        }

        vertexArray_ = std::exchange(other.vertexArray_, 0);
        vertexBuffer_ = std::exchange(other.vertexBuffer_, 0);
        indexBuffer_ = std::exchange(other.indexBuffer_, 0);
        indexCount_ = std::exchange(other.indexCount_, 0);
        primitive_ = other.primitive_;
    }
    return *this;
}

void Mesh::draw() const {
    glBindVertexArray(vertexArray_);
    glDrawElements(primitive_, indexCount_, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}
