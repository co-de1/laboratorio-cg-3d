#pragma once

#include "Vector3.hpp"

#include <array>

class Matrix4 {
private:
    std::array<std::array<double, 4>, 4> values;

public:
    Matrix4();

    static Matrix4 identity();
    static Matrix4 translation(double tx, double ty, double tz);
    static Matrix4 scale(double sx, double sy, double sz);
    static Matrix4 rotationX(double radians);
    static Matrix4 rotationY(double radians);
    static Matrix4 rotationZ(double radians);
    static Matrix4 lookAt(const Vector3& eye,
                          const Vector3& target,
                          const Vector3& up);
    static Matrix4 perspective(double verticalFovRadians,
                               double aspectRatio,
                               double nearPlane,
                               double farPlane);
    static Matrix4 orthographic(double left,
                                double right,
                                double bottom,
                                double top,
                                double nearPlane,
                                double farPlane);

    double at(int row, int column) const;

    Matrix4 operator*(const Matrix4& other) const;
    Matrix4 transposed() const;
    Matrix4 inverted() const;
    Vector3 transformDirection(const Vector3& direction) const;
    std::array<double, 4> operator*(
        const std::array<double, 4>& vector) const;
    Vector3 transformPoint(const Vector3& point) const;
};
