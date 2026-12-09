#include "Matrix4.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace {

void requireFinite(double value, const char* message) {
    if (!std::isfinite(value)) {
        throw std::invalid_argument(message);
    }
}

} // namespace

Matrix4::Matrix4() : values{} {
}

Matrix4 Matrix4::identity() {
    Matrix4 result;
    for (int i = 0; i < 4; ++i) {
        result.values[i][i] = 1.0;
    }
    return result;
}

Matrix4 Matrix4::translation(double tx, double ty, double tz) {
    Matrix4 result = identity();
    result.values[0][3] = tx;
    result.values[1][3] = ty;
    result.values[2][3] = tz;
    return result;
}

Matrix4 Matrix4::scale(double sx, double sy, double sz) {
    Matrix4 result = identity();
    result.values[0][0] = sx;
    result.values[1][1] = sy;
    result.values[2][2] = sz;
    return result;
}

Matrix4 Matrix4::rotationX(double radians) {
    Matrix4 result = identity();
    const double cosine = std::cos(radians);
    const double sine = std::sin(radians);
    result.values[1][1] = cosine;
    result.values[1][2] = -sine;
    result.values[2][1] = sine;
    result.values[2][2] = cosine;
    return result;
}

Matrix4 Matrix4::rotationY(double radians) {
    Matrix4 result = identity();
    const double cosine = std::cos(radians);
    const double sine = std::sin(radians);
    result.values[0][0] = cosine;
    result.values[0][2] = sine;
    result.values[2][0] = -sine;
    result.values[2][2] = cosine;
    return result;
}

Matrix4 Matrix4::rotationZ(double radians) {
    Matrix4 result = identity();
    const double cosine = std::cos(radians);
    const double sine = std::sin(radians);
    result.values[0][0] = cosine;
    result.values[0][1] = -sine;
    result.values[1][0] = sine;
    result.values[1][1] = cosine;
    return result;
}

Matrix4 Matrix4::lookAt(const Vector3& eye,
                        const Vector3& target,
                        const Vector3& up) {
    const Vector3 forward = (target - eye).normalized();
    const Vector3 side = forward.cross(up).normalized();
    const Vector3 cameraUp = side.cross(forward);

    Matrix4 result = identity();
    result.values[0][0] = side.x;
    result.values[0][1] = side.y;
    result.values[0][2] = side.z;
    result.values[0][3] = -side.dot(eye);
    result.values[1][0] = cameraUp.x;
    result.values[1][1] = cameraUp.y;
    result.values[1][2] = cameraUp.z;
    result.values[1][3] = -cameraUp.dot(eye);
    result.values[2][0] = -forward.x;
    result.values[2][1] = -forward.y;
    result.values[2][2] = -forward.z;
    result.values[2][3] = forward.dot(eye);
    return result;
}

Matrix4 Matrix4::perspective(double verticalFovRadians,
                             double aspectRatio,
                             double nearPlane,
                             double farPlane) {
    requireFinite(verticalFovRadians, "Campo de visao deve ser finito");
    requireFinite(aspectRatio, "Proporcao deve ser finita");
    requireFinite(nearPlane, "Plano proximo deve ser finito");
    requireFinite(farPlane, "Plano distante deve ser finito");

    if (verticalFovRadians <= 0.0 || verticalFovRadians >= 3.14159265358979323846 ||
        aspectRatio <= 0.0 || nearPlane <= 0.0 || farPlane <= nearPlane) {
        throw std::invalid_argument("Parametros de perspectiva invalidos");
    }

    const double focalLength = 1.0 / std::tan(verticalFovRadians / 2.0);
    Matrix4 result;
    result.values[0][0] = focalLength / aspectRatio;
    result.values[1][1] = focalLength;
    result.values[2][2] = -(farPlane + nearPlane) / (farPlane - nearPlane);
    result.values[2][3] = -(2.0 * farPlane * nearPlane) /
                          (farPlane - nearPlane);
    result.values[3][2] = -1.0;
    return result;
}

Matrix4 Matrix4::orthographic(double left,
                              double right,
                              double bottom,
                              double top,
                              double nearPlane,
                              double farPlane) {
    requireFinite(left, "Limite esquerdo deve ser finito");
    requireFinite(right, "Limite direito deve ser finito");
    requireFinite(bottom, "Limite inferior deve ser finito");
    requireFinite(top, "Limite superior deve ser finito");
    requireFinite(nearPlane, "Plano proximo deve ser finito");
    requireFinite(farPlane, "Plano distante deve ser finito");

    if (left == right || bottom == top || nearPlane == farPlane) {
        throw std::invalid_argument("Limites ortograficos invalidos");
    }

    Matrix4 result = identity();
    result.values[0][0] = 2.0 / (right - left);
    result.values[1][1] = 2.0 / (top - bottom);
    result.values[2][2] = -2.0 / (farPlane - nearPlane);
    result.values[0][3] = -(right + left) / (right - left);
    result.values[1][3] = -(top + bottom) / (top - bottom);
    result.values[2][3] = -(farPlane + nearPlane) / (farPlane - nearPlane);
    return result;
}

double Matrix4::at(int row, int column) const {
    return values.at(static_cast<std::size_t>(row))
                 .at(static_cast<std::size_t>(column));
}

Matrix4 Matrix4::transposed() const {
    Matrix4 result;
    for (int row = 0; row < 4; ++row) {
        for (int column = 0; column < 4; ++column) {
            result.values[row][column] = values[column][row];
        }
    }
    return result;
}

Matrix4 Matrix4::inverted() const {
    std::array<std::array<double, 8>, 4> augmented{};
    for (int row = 0; row < 4; ++row) {
        for (int column = 0; column < 4; ++column) {
            augmented[row][column] =
                values[static_cast<std::size_t>(row)]
                      [static_cast<std::size_t>(column)];
        }
        augmented[row][row + 4] = 1.0;
    }

    for (int pivot = 0; pivot < 4; ++pivot) {
        int pivotRow = pivot;
        for (int row = pivot + 1; row < 4; ++row) {
            if (std::abs(augmented[row][pivot]) >
                std::abs(augmented[pivotRow][pivot])) {
                pivotRow = row;
            }
        }
        if (std::abs(augmented[pivotRow][pivot]) < 1e-12) {
            throw std::domain_error("Nao existe matriz normal para escala singular");
        }
        if (pivotRow != pivot) {
            std::swap(augmented[pivot], augmented[pivotRow]);
        }

        const double divisor = augmented[pivot][pivot];
        for (int column = 0; column < 8; ++column) {
            augmented[pivot][column] /= divisor;
        }
        for (int row = 0; row < 4; ++row) {
            if (row == pivot) {
                continue;
            }
            const double factor = augmented[row][pivot];
            for (int column = 0; column < 8; ++column) {
                augmented[row][column] -= factor * augmented[pivot][column];
            }
        }
    }

    Matrix4 result;
    for (int row = 0; row < 4; ++row) {
        for (int column = 0; column < 4; ++column) {
            result.values[row][column] = augmented[row][column + 4];
        }
    }
    return result;
}

Vector3 Matrix4::transformDirection(const Vector3& direction) const {
    const std::array<double, 4> transformed =
        *this * std::array<double, 4>{direction.x, direction.y, direction.z, 0.0};
    return {transformed[0], transformed[1], transformed[2]};
}

Matrix4 Matrix4::operator*(const Matrix4& other) const {
    Matrix4 result;
    for (int row = 0; row < 4; ++row) {
        for (int column = 0; column < 4; ++column) {
            for (int inner = 0; inner < 4; ++inner) {
                result.values[row][column] +=
                    values[row][inner] * other.values[inner][column];
            }
        }
    }
    return result;
}

std::array<double, 4> Matrix4::operator*(
    const std::array<double, 4>& vector) const {
    std::array<double, 4> result{};
    for (int row = 0; row < 4; ++row) {
        for (int column = 0; column < 4; ++column) {
            result[row] += values[row][column] *
                           vector[static_cast<std::size_t>(column)];
        }
    }
    return result;
}

Vector3 Matrix4::transformPoint(const Vector3& point) const {
    const std::array<double, 4> transformed =
        *this * std::array<double, 4>{point.x, point.y, point.z, 1.0};
    if (transformed[3] == 0.0) {
        throw std::domain_error("Ponto transformado possui coordenada w nula");
    }
    return {transformed[0] / transformed[3],
            transformed[1] / transformed[3],
            transformed[2] / transformed[3]};
}
