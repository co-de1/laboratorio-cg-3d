#include "Transform3D.hpp"

Transform3D::Transform3D()
    : position(), rotation(), scale(1.0, 1.0, 1.0) {
}

Matrix4 Transform3D::modelMatrix() const {
    return Matrix4::translation(position.x, position.y, position.z) *
           Matrix4::rotationZ(rotation.z) *
           Matrix4::rotationY(rotation.y) *
           Matrix4::rotationX(rotation.x) *
           Matrix4::scale(scale.x, scale.y, scale.z);
}

Matrix4 Transform3D::normalMatrix() const {
    return modelMatrix().inverted().transposed();
}
