#pragma once

#include <array>

class Matrix3 {
private:
    std::array<std::array<double, 3>, 3> values;

    friend class Matrix3TestAccess;

public:
    Matrix3();

    static Matrix3 identity();
    static Matrix3 translation(double tx, double ty);
    static Matrix3 rotation(double radians);
    static Matrix3 scale(double sx, double sy);
    static Matrix3 reflectionX();
    static Matrix3 reflectionY();
    static Matrix3 shear(double shx, double shy);

    double at(int row, int column) const;

    // Multiplicação entre duas matrizes
    Matrix3 operator*(const Matrix3& other) const;

    // Multiplicação entre matriz e vetor homogêneo
    std::array<double, 3> operator*(
        const std::array<double, 3>& point
    ) const;

    void print() const;
};
