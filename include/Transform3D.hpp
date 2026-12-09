#pragma once

#include "Matrix4.hpp"
#include "Vector3.hpp"

class Transform3D {
public:
    Vector3 position;
    Vector3 rotation;
    Vector3 scale;

    Transform3D();

    Matrix4 modelMatrix() const;
    Matrix4 normalMatrix() const;
};
