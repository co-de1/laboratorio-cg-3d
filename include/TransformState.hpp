#pragma once

#include "Matrix3.hpp"

#include <array>
#include <vector>

enum class TransformType {
    Translation,
    Rotation,
    Scale,
    ReflectionX,
    ReflectionY,
    Shear
};

struct TransformOperation {
    TransformType type;
    double first;
    double second;
};

class TransformState {
private:
    std::array<std::array<double, 3>, 3> originalVertices;
    std::array<std::array<double, 3>, 3> transformedVertices;
    std::vector<TransformOperation> operations;
    Matrix3 result;

public:
    // Estes valores representam a proxima operacao selecionada.
    // Eles nao alteram a matriz nem os vertices ate addSelectedOperation().
    TransformType selectedType = TransformType::Translation;
    double tx = 0.0;
    double ty = 0.0;
    double rotationDegrees = 0.0;
    double sx = 1.0;
    double sy = 1.0;
    double shx = 0.0;
    double shy = 0.0;

    TransformState();

    void reset();
    void addSelectedOperation();
    void undo();
    void recompute();

    const Matrix3& getResult() const;
    const std::array<std::array<double, 3>, 3>& getOriginalVertices() const;
    const std::array<std::array<double, 3>, 3>& getTransformedVertices() const;
    const std::vector<TransformOperation>& getOperations() const;
};
