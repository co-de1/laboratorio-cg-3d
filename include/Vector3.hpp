#pragma once

#include <cmath>
#include <stdexcept>

class Vector3 {
public:
    double x;
    double y;
    double z;

    constexpr Vector3(double xValue = 0.0,
                      double yValue = 0.0,
                      double zValue = 0.0)
        : x(xValue), y(yValue), z(zValue) {
    }

    constexpr Vector3 operator+(const Vector3& other) const {
        return {x + other.x, y + other.y, z + other.z};
    }

    constexpr Vector3 operator-(const Vector3& other) const {
        return {x - other.x, y - other.y, z - other.z};
    }

    constexpr Vector3 operator*(double scalar) const {
        return {x * scalar, y * scalar, z * scalar};
    }

    constexpr Vector3 operator/(double scalar) const {
        return {x / scalar, y / scalar, z / scalar};
    }

    constexpr double dot(const Vector3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }

    constexpr Vector3 cross(const Vector3& other) const {
        return {y * other.z - z * other.y,
                z * other.x - x * other.z,
                x * other.y - y * other.x};
    }

    double length() const {
        return std::sqrt(dot(*this));
    }

    Vector3 normalized() const {
        const double magnitude = length();
        if (magnitude == 0.0) {
            throw std::domain_error("Nao e possivel normalizar vetor nulo");
        }
        return *this / magnitude;
    }

    friend constexpr Vector3 operator*(double scalar, const Vector3& vector) {
        return vector * scalar;
    }
};
