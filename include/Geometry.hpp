#pragma once

#include <cstdint>
#include <vector>

struct MeshVertex {
    float x;
    float y;
    float z;
    float r;
    float g;
    float b;
    float nx;
    float ny;
    float nz;
};

struct GeometryData {
    std::vector<MeshVertex> vertices;
    std::vector<std::uint32_t> indices;
};

enum class PrimitiveType {
    Cube,
    Sphere,
    Cylinder,
    Cone,
    Plane
};

GeometryData generateCubeGeometry();
GeometryData generateSphereGeometry();
GeometryData generateCylinderGeometry();
GeometryData generateConeGeometry();
GeometryData generatePlaneGeometry();
GeometryData generateGeometry(PrimitiveType primitive);
const char* primitiveName(PrimitiveType primitive);
