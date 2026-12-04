#include "Matrix3.hpp"

#include <cmath>
#include <iostream>

// Inicializa a matriz com zeros
Matrix3::Matrix3() {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            values[i][j] = 0.0;
        }
    }
}

// Matriz identidade
Matrix3 Matrix3::identity() {
    Matrix3 result;

    for (int i = 0; i < 3; ++i) {
        result.values[i][i] = 1.0;
    }

    return result;
}

// Matriz de translação
Matrix3 Matrix3::translation(double tx, double ty) {
    Matrix3 result = identity();

    result.values[0][2] = tx;
    result.values[1][2] = ty;

    return result;
}

// Matriz de rotação no sentido anti-horário
Matrix3 Matrix3::rotation(double radians) {
    Matrix3 result = identity();
    const double cosine = std::cos(radians);
    const double sine = std::sin(radians);

    result.values[0][0] = cosine;
    result.values[0][1] = -sine;
    result.values[1][0] = sine;
    result.values[1][1] = cosine;

    return result;
}

Matrix3 Matrix3::scale(double sx, double sy) {
    Matrix3 result = identity();
    result.values[0][0] = sx;
    result.values[1][1] = sy;
    return result;
}

Matrix3 Matrix3::reflectionX() {
    Matrix3 result = identity();
    result.values[1][1] = -1.0;
    return result;
}

Matrix3 Matrix3::reflectionY() {
    Matrix3 result = identity();
    result.values[0][0] = -1.0;
    return result;
}

// x' = x + shx*y e y' = y + shy*x
Matrix3 Matrix3::shear(double shx, double shy) {
    Matrix3 result = identity();
    result.values[0][1] = shx;
    result.values[1][0] = shy;
    return result;
}

double Matrix3::at(int row, int column) const {
    return values.at(static_cast<std::size_t>(row))
                    .at(static_cast<std::size_t>(column));
}

// Multiplicação matriz x matriz
Matrix3 Matrix3::operator*(const Matrix3& other) const {
    Matrix3 result;

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {

            for (int k = 0; k < 3; ++k) {
                result.values[i][j] +=
                    values[i][k] * other.values[k][j];
            }
        }
    }

    return result;
}

// Multiplicação matriz x vetor
std::array<double, 3> Matrix3::operator*(
    const std::array<double, 3>& point
) const {

    std::array<double, 3> result = {0.0, 0.0, 0.0};

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            result[i] += values[i][j] * point[j];
        }
    }

    return result;
}

// Exibição da matriz
void Matrix3::print() const {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            std::cout << values[i][j] << "\t";
        }

        std::cout << '\n';
    }
}
