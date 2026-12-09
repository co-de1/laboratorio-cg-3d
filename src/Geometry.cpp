#include "Geometry.hpp"

#include <array>
#include <cmath>
#include <stdexcept>

namespace {

constexpr double PI = 3.14159265358979323846;
constexpr std::uint32_t SPHERE_SECTORS = 24;
constexpr std::uint32_t SPHERE_STACKS = 16;
constexpr std::uint32_t RADIAL_SEGMENTS = 24;

void addFace(GeometryData& geometry,
             const std::array<std::array<float, 3>, 4>& corners,
             const std::array<float, 3>& color,
             const std::array<float, 3>& normal) {
    const std::uint32_t first =
        static_cast<std::uint32_t>(geometry.vertices.size());
    for (const auto& corner : corners) {
        geometry.vertices.push_back(
            {corner[0], corner[1], corner[2],
             color[0], color[1], color[2],
             normal[0], normal[1], normal[2]});
    }
    geometry.indices.insert(geometry.indices.end(),
                            {first, first + 1, first + 2,
                             first, first + 2, first + 3});
}

void addTriangle(GeometryData& geometry,
                 std::uint32_t first,
                 std::uint32_t second,
                 std::uint32_t third) {
    geometry.indices.push_back(first);
    geometry.indices.push_back(second);
    geometry.indices.push_back(third);
}

} // namespace

GeometryData generateCubeGeometry() {
    GeometryData geometry;
    geometry.vertices.reserve(24);
    geometry.indices.reserve(36);

    addFace(geometry,
            {{{-1, -1, 1}, {1, -1, 1}, {1, 1, 1}, {-1, 1, 1}}},
            {{0.95f, 0.24f, 0.22f}}, {{0.0f, 0.0f, 1.0f}});
    addFace(geometry,
            {{{1, -1, -1}, {-1, -1, -1}, {-1, 1, -1}, {1, 1, -1}}},
            {{0.22f, 0.72f, 0.92f}}, {{0.0f, 0.0f, -1.0f}});
    addFace(geometry,
            {{{1, -1, 1}, {1, -1, -1}, {1, 1, -1}, {1, 1, 1}}},
            {{0.98f, 0.62f, 0.18f}}, {{1.0f, 0.0f, 0.0f}});
    addFace(geometry,
            {{{-1, -1, -1}, {-1, -1, 1}, {-1, 1, 1}, {-1, 1, -1}}},
            {{0.70f, 0.35f, 0.88f}}, {{-1.0f, 0.0f, 0.0f}});
    addFace(geometry,
            {{{-1, 1, 1}, {1, 1, 1}, {1, 1, -1}, {-1, 1, -1}}},
            {{0.30f, 0.82f, 0.42f}}, {{0.0f, 1.0f, 0.0f}});
    addFace(geometry,
            {{{-1, -1, -1}, {1, -1, -1}, {1, -1, 1}, {-1, -1, 1}}},
            {{0.95f, 0.82f, 0.22f}}, {{0.0f, -1.0f, 0.0f}});

    return geometry;
}

GeometryData generateSphereGeometry() {
    GeometryData geometry;
    geometry.vertices.reserve((SPHERE_STACKS + 1) * (SPHERE_SECTORS + 1));
    geometry.indices.reserve(6 * SPHERE_SECTORS * (SPHERE_STACKS - 1));

    for (std::uint32_t stack = 0; stack <= SPHERE_STACKS; ++stack) {
        const double phi = PI * static_cast<double>(stack) / SPHERE_STACKS;
        const double ringRadius = std::sin(phi);
        const double y = std::cos(phi);
        for (std::uint32_t sector = 0; sector <= SPHERE_SECTORS; ++sector) {
            const double theta =
                2.0 * PI * static_cast<double>(sector) / SPHERE_SECTORS;
            const float x =
                static_cast<float>(ringRadius * std::cos(theta));
            const float z =
                static_cast<float>(ringRadius * std::sin(theta));
            const float vertexY = static_cast<float>(y);
            geometry.vertices.push_back(
                {x, vertexY, z,
                 0.35f + 0.35f * (x + 1.0f) / 2.0f,
                 0.45f + 0.35f * (vertexY + 1.0f) / 2.0f,
                 0.82f, x, vertexY, z});
        }
    }

    const std::uint32_t rowLength = SPHERE_SECTORS + 1;
    for (std::uint32_t stack = 0; stack < SPHERE_STACKS; ++stack) {
        for (std::uint32_t sector = 0; sector < SPHERE_SECTORS; ++sector) {
            const std::uint32_t topLeft = stack * rowLength + sector;
            const std::uint32_t topRight = topLeft + 1;
            const std::uint32_t bottomLeft = topLeft + rowLength;
            const std::uint32_t bottomRight = bottomLeft + 1;

            if (stack > 0) {
                addTriangle(geometry, topLeft, topRight, bottomLeft);
            }
            if (stack + 1 < SPHERE_STACKS) {
                addTriangle(geometry, topRight, bottomRight, bottomLeft);
            }
        }
    }
    return geometry;
}

GeometryData generateCylinderGeometry() {
    GeometryData geometry;
    geometry.vertices.reserve(
        2 * (RADIAL_SEGMENTS + 1) + 2 * (RADIAL_SEGMENTS + 2));
    geometry.indices.reserve(12 * RADIAL_SEGMENTS);

    for (std::uint32_t level = 0; level < 2; ++level) {
        const float y = level == 0 ? -1.0f : 1.0f;
        for (std::uint32_t segment = 0; segment <= RADIAL_SEGMENTS; ++segment) {
            const double angle =
                2.0 * PI * static_cast<double>(segment) / RADIAL_SEGMENTS;
            const float x = static_cast<float>(std::cos(angle));
            const float z = static_cast<float>(std::sin(angle));
            geometry.vertices.push_back(
                {x, y, z,
                 0.25f + 0.55f * (x + 1.0f) / 2.0f,
                 level == 0 ? 0.72f : 0.88f,
                 0.38f + 0.4f * (z + 1.0f) / 2.0f,
                 x, 0.0f, z});
        }
    }

    for (std::uint32_t segment = 0; segment < RADIAL_SEGMENTS; ++segment) {
        const std::uint32_t bottom = segment;
        const std::uint32_t bottomNext = segment + 1;
        const std::uint32_t top = RADIAL_SEGMENTS + 1 + segment;
        const std::uint32_t topNext = top + 1;
        addTriangle(geometry, bottom, top, topNext);
        addTriangle(geometry, bottom, topNext, bottomNext);
    }

    const std::uint32_t bottomCenter =
        static_cast<std::uint32_t>(geometry.vertices.size());
    geometry.vertices.push_back(
        {0.0f, -1.0f, 0.0f, 0.24f, 0.60f, 0.34f,
         0.0f, -1.0f, 0.0f});
    const std::uint32_t bottomRing =
        static_cast<std::uint32_t>(geometry.vertices.size());
    for (std::uint32_t segment = 0; segment <= RADIAL_SEGMENTS; ++segment) {
        const double angle =
            2.0 * PI * static_cast<double>(segment) / RADIAL_SEGMENTS;
        geometry.vertices.push_back(
            {static_cast<float>(std::cos(angle)), -1.0f,
             static_cast<float>(std::sin(angle)),
             0.24f, 0.60f, 0.34f,
             0.0f, -1.0f, 0.0f});
    }
    for (std::uint32_t segment = 0; segment < RADIAL_SEGMENTS; ++segment) {
        addTriangle(geometry, bottomCenter,
                    bottomRing + segment, bottomRing + segment + 1);
    }

    const std::uint32_t topCenter =
        static_cast<std::uint32_t>(geometry.vertices.size());
    geometry.vertices.push_back(
        {0.0f, 1.0f, 0.0f, 0.34f, 0.82f, 0.46f,
         0.0f, 1.0f, 0.0f});
    const std::uint32_t topRing =
        static_cast<std::uint32_t>(geometry.vertices.size());
    for (std::uint32_t segment = 0; segment <= RADIAL_SEGMENTS; ++segment) {
        const double angle =
            2.0 * PI * static_cast<double>(segment) / RADIAL_SEGMENTS;
        geometry.vertices.push_back(
            {static_cast<float>(std::cos(angle)), 1.0f,
             static_cast<float>(std::sin(angle)),
             0.34f, 0.82f, 0.46f,
             0.0f, 1.0f, 0.0f});
    }
    for (std::uint32_t segment = 0; segment < RADIAL_SEGMENTS; ++segment) {
        addTriangle(geometry, topCenter,
                    topRing + segment + 1, topRing + segment);
    }
    return geometry;
}

GeometryData generateConeGeometry() {
    GeometryData geometry;
    geometry.vertices.reserve(3 * RADIAL_SEGMENTS + 3);
    geometry.indices.reserve(6 * RADIAL_SEGMENTS);

    for (std::uint32_t segment = 0; segment <= RADIAL_SEGMENTS; ++segment) {
        const double angle =
            2.0 * PI * static_cast<double>(segment) / RADIAL_SEGMENTS;
        const float x = static_cast<float>(std::cos(angle));
        const float z = static_cast<float>(std::sin(angle));
        geometry.vertices.push_back(
            {x, -1.0f, z, 0.95f, 0.52f, 0.18f,
             x * 0.8944271909999159f, 0.4472135954999579f, z * 0.8944271909999159f});
    }

    const std::uint32_t apexStart =
        static_cast<std::uint32_t>(geometry.vertices.size());
    for (std::uint32_t segment = 0; segment < RADIAL_SEGMENTS; ++segment) {
        const double angle =
            2.0 * PI * (static_cast<double>(segment) + 0.5) /
            RADIAL_SEGMENTS;
        geometry.vertices.push_back(
            {0.0f, 1.0f, 0.0f,
             static_cast<float>(0.95 - 0.2 * std::cos(angle)),
             0.42f,
             static_cast<float>(0.22 + 0.2 * std::sin(angle)),
             static_cast<float>(std::cos(angle) * 0.8944271909999159),
             0.4472135954999579f,
             static_cast<float>(std::sin(angle) * 0.8944271909999159)});
    }

    for (std::uint32_t segment = 0; segment < RADIAL_SEGMENTS; ++segment) {
        addTriangle(geometry, segment, apexStart + segment, segment + 1);
    }

    const std::uint32_t baseCenter =
        static_cast<std::uint32_t>(geometry.vertices.size());
    geometry.vertices.push_back(
        {0.0f, -1.0f, 0.0f, 0.78f, 0.36f, 0.12f,
         0.0f, -1.0f, 0.0f});
    const std::uint32_t baseRing =
        static_cast<std::uint32_t>(geometry.vertices.size());
    for (std::uint32_t segment = 0; segment <= RADIAL_SEGMENTS; ++segment) {
        const double angle =
            2.0 * PI * static_cast<double>(segment) / RADIAL_SEGMENTS;
        geometry.vertices.push_back(
            {static_cast<float>(std::cos(angle)), -1.0f,
             static_cast<float>(std::sin(angle)),
             0.78f, 0.36f, 0.12f,
             0.0f, -1.0f, 0.0f});
    }
    for (std::uint32_t segment = 0; segment < RADIAL_SEGMENTS; ++segment) {
        addTriangle(geometry, baseCenter,
                    baseRing + segment, baseRing + segment + 1);
    }
    return geometry;
}

GeometryData generatePlaneGeometry() {
    GeometryData geometry;
    geometry.vertices = {
        {-1.0f, 0.0f, -1.0f, 0.24f, 0.68f, 0.78f, 0.0f, 1.0f, 0.0f},
        {-1.0f, 0.0f, 1.0f, 0.24f, 0.68f, 0.78f, 0.0f, 1.0f, 0.0f},
        {1.0f, 0.0f, 1.0f, 0.34f, 0.82f, 0.90f, 0.0f, 1.0f, 0.0f},
        {1.0f, 0.0f, -1.0f, 0.34f, 0.82f, 0.90f, 0.0f, 1.0f, 0.0f}
    };
    geometry.indices = {0, 1, 2, 0, 2, 3};
    return geometry;
}

GeometryData generateGeometry(PrimitiveType primitive) {
    switch (primitive) {
    case PrimitiveType::Cube: return generateCubeGeometry();
    case PrimitiveType::Sphere: return generateSphereGeometry();
    case PrimitiveType::Cylinder: return generateCylinderGeometry();
    case PrimitiveType::Cone: return generateConeGeometry();
    case PrimitiveType::Plane: return generatePlaneGeometry();
    }
    throw std::invalid_argument("Tipo de primitiva 3D desconhecido");
}

const char* primitiveName(PrimitiveType primitive) {
    switch (primitive) {
    case PrimitiveType::Cube: return "CUBE";
    case PrimitiveType::Sphere: return "SPHERE";
    case PrimitiveType::Cylinder: return "CYLINDER";
    case PrimitiveType::Cone: return "CONE";
    case PrimitiveType::Plane: return "PLANE";
    }
    throw std::invalid_argument("Tipo de primitiva 3D desconhecido");
}
