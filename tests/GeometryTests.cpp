#include "Geometry.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

struct Vector3 {
    double x;
    double y;
    double z;
};

Vector3 subtract(const MeshVertex& a, const MeshVertex& b) {
    return {static_cast<double>(a.x) - b.x,
            static_cast<double>(a.y) - b.y,
            static_cast<double>(a.z) - b.z};
}

Vector3 cross(const Vector3& a, const Vector3& b) {
    return {a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x};
}

double dot(const Vector3& a, const Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

void require(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "Falhou: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void validateGeometry(const GeometryData& geometry,
                      std::size_t expectedVertices,
                      std::size_t expectedIndices,
                      bool plane,
                      const char* name) {
    const std::string prefix = std::string(name) + ": ";
    require(!geometry.vertices.empty(), prefix + "geometria sem vertices");
    require(!geometry.indices.empty(), prefix + "geometria sem indices");
    require(geometry.vertices.size() == expectedVertices,
            prefix + "quantidade de vertices inesperada");
    require(geometry.indices.size() == expectedIndices,
            prefix + "quantidade de indices inesperada");
    require(geometry.indices.size() % 3 == 0,
            prefix + "indices nao formam triangulos completos");

    for (const std::uint32_t index : geometry.indices) {
        require(index < geometry.vertices.size(),
                prefix + "indice fora dos vertices");
    }

    for (const MeshVertex& vertex : geometry.vertices) {
        const double length =
            std::sqrt(static_cast<double>(vertex.nx) * vertex.nx +
                      static_cast<double>(vertex.ny) * vertex.ny +
                      static_cast<double>(vertex.nz) * vertex.nz);
        require(std::abs(length - 1.0) < 1e-5,
                prefix + "normal nao esta normalizada");
    }

    for (std::size_t i = 0; i < geometry.indices.size(); i += 3) {
        const std::uint32_t ia = geometry.indices[i];
        const std::uint32_t ib = geometry.indices[i + 1];
        const std::uint32_t ic = geometry.indices[i + 2];
        require(ia != ib && ib != ic && ia != ic,
                prefix + "triangulo repete indice");

        const MeshVertex& a = geometry.vertices[ia];
        const MeshVertex& b = geometry.vertices[ib];
        const MeshVertex& c = geometry.vertices[ic];
        const Vector3 normal = cross(subtract(b, a), subtract(c, a));
        require(dot(normal, normal) > 1e-12,
                prefix + "triangulo degenerado");

        if (plane) {
            require(normal.y > 0.0 &&
                        std::abs(normal.x) < 1e-12 &&
                        std::abs(normal.z) < 1e-12,
                    prefix + "winding do plano nao aponta para +Y");
        } else {
            const Vector3 centroid{
                (static_cast<double>(a.x) + b.x + c.x) / 3.0,
                (static_cast<double>(a.y) + b.y + c.y) / 3.0,
                (static_cast<double>(a.z) + b.z + c.z) / 3.0
            };
            require(dot(normal, centroid) > 0.0,
                    prefix + "triangulo de solido nao aponta para fora");
        }
    }
}

void testCubeGeometry() {
    validateGeometry(generateCubeGeometry(), 24, 36, false, "cubo");
}

void testSphereGeometry() {
    validateGeometry(generateSphereGeometry(), 425, 2160, false, "esfera");
}

void testCylinderGeometry() {
    validateGeometry(generateCylinderGeometry(), 102, 288, false, "cilindro");
}

void testConeGeometry() {
    validateGeometry(generateConeGeometry(), 75, 144, false, "cone");
}

void testPlaneGeometry() {
    validateGeometry(generatePlaneGeometry(), 4, 6, true, "plano");
}

void testPrimitiveDispatch() {
    const PrimitiveType types[] = {
        PrimitiveType::Cube,
        PrimitiveType::Sphere,
        PrimitiveType::Cylinder,
        PrimitiveType::Cone,
        PrimitiveType::Plane
    };
    const char* names[] = {"CUBE", "SPHERE", "CYLINDER", "CONE", "PLANE"};
    for (std::size_t i = 0; i < 5; ++i) {
        require(std::string(primitiveName(types[i])) == names[i],
                "nome de primitiva");
        const GeometryData geometry = generateGeometry(types[i]);
        require(!geometry.vertices.empty() && !geometry.indices.empty(),
                "dispatch de geometria");
    }
}

} // namespace

int main() {
    testCubeGeometry();
    testSphereGeometry();
    testCylinderGeometry();
    testConeGeometry();
    testPlaneGeometry();
    testPrimitiveDispatch();
    std::cout << "Todos os testes de geometrias passaram.\n";
    return EXIT_SUCCESS;
}
